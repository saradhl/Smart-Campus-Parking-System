#include "doctest.h"
#include "TestSystem.h"

// AT-05A: Lot A (capacity 30) shows 10 free; sensors report 23 occupied -> 7 free; Lot B unchanged
TEST_CASE_FIXTURE(SystemFixture, "AT-05A Refresh displayed availability per parking area")
{
    ParkingArea* lotA = store.findArea(1);
    ParkingArea* lotB = store.findArea(2);
    REQUIRE(areas.receiveSensorUpdate(1, 20).success);
    REQUIRE(lotA->getAvailableSpaces() == 10);
    int lotBBefore = lotB->getAvailableSpaces();

    CHECK(areas.receiveSensorUpdate(1, 23).success);
    CHECK(lotA->getAvailableSpaces() == 7);
    CHECK(areas.availabilityText(lotA) == "7 of 30 free");
    CHECK(lotB->getAvailableSpaces() == lotBBefore);
}

// NFR-AVL-02: no heartbeat for more than 10 minutes -> "Data unavailable" and no offers
TEST_CASE_FIXTURE(SystemFixture, "NFR-AVL-02 Sensor heartbeat failure")
{
    ParkingArea* lotA = store.findArea(1);
    DateUtils::advanceClock(11);
    CHECK_FALSE(lotA->isDataAvailable());
    CHECK(areas.availabilityText(lotA) == "Data unavailable");

    // Mona is waiting for Lot A, but no offer is sent while the data is unavailable
    waitingList.checkAvailability(lotA);
    CHECK(store.getWaitingListEntries()[0]->getStatus() == "Waiting");

    // Updates resume -> offers resume
    CHECK(areas.receiveSensorUpdate(1, 29).success);
    CHECK(store.getWaitingListEntries()[0]->getStatus() == "Offered");
}

// AT-12A: join Lot A (0 free) works; Lot B (free spaces) creates no entry
TEST_CASE_FIXTURE(SystemFixture, "AT-12A Enroll only in a full lot")
{
    Driver* u1 = driver(1001);
    WaitingListEntry* entry = waitingList.addToList(u1, store.findArea(1));
    REQUIRE(entry != nullptr);
    CHECK(entry->getRequestTime() == "2026-12-13 10:00:00");

    CHECK(waitingList.addToList(u1, store.findArea(2)) == nullptr);
    CHECK(waitingList.getEntriesOf(1001).size() == 1);
}

// AT-13A: S1 08:00, F1 08:02, E1 08:03, D1 (approved disability) 08:05, S2 (unapproved proof) 08:06
TEST_CASE_FIXTURE(SystemFixture, "AT-13A Rank by approved priority and then time")
{
    ParkingArea* lot = addFullArea(10, 20);
    Driver* s1 = addDriver(7001, "Student", false, "");
    Driver* f1 = addDriver(7002, "Faculty", false, "");
    Driver* e1 = addDriver(7003, "Staff", false, "");
    Driver* d1 = addDriver(7004, "Student", true, "d1_proof.pdf");
    Driver* s2 = addDriver(7005, "Student", false, "s2_proof.pdf");

    DateUtils::setClock("2026-12-14 08:00:00");
    lot->recordHeartbeat();
    WaitingListEntry* eS1 = waitingList.addToList(s1, lot);
    DateUtils::setClock("2026-12-14 08:02:00");
    WaitingListEntry* eF1 = waitingList.addToList(f1, lot);
    DateUtils::setClock("2026-12-14 08:03:00");
    WaitingListEntry* eE1 = waitingList.addToList(e1, lot);
    DateUtils::setClock("2026-12-14 08:05:00");
    WaitingListEntry* eD1 = waitingList.addToList(d1, lot);
    DateUtils::setClock("2026-12-14 08:06:00");
    WaitingListEntry* eS2 = waitingList.addToList(s2, lot);

    std::vector<WaitingListEntry*> queue = waitingList.getQueue(lot);
    REQUIRE(queue.size() == 5);
    CHECK(queue[0] == eD1);
    CHECK(queue[1] == eF1);
    CHECK(queue[2] == eE1);
    CHECK(queue[3] == eS1);
    CHECK(queue[4] == eS2);
}

// AT-14A: one free space, two queued; the top user gets the offer and accepts after 4 minutes
TEST_CASE_FIXTURE(SystemFixture, "AT-14A Offer and confirm when a space stays available")
{
    ParkingArea* lotA = store.findArea(1);
    WaitingListEntry* mona = store.getWaitingListEntries()[0];   // Staff, already waiting
    WaitingListEntry* ahmed = waitingList.addToList(driver(1001), lotA);
    REQUIRE(ahmed != nullptr);

    REQUIRE(areas.receiveSensorUpdate(1, 29).success);   // one free space
    CHECK(mona->getStatus() == "Offered");
    CHECK(ahmed->getStatus() == "Waiting");
    CHECK(hasNotification(1003, "A space is free in Lot A"));
    CHECK(lotA->getAvailableSpaces() == 1);               // nothing reserved by the offer

    DateUtils::advanceClock(4);
    CHECK(waitingList.confirmAcceptance(mona));           // mona is deleted after this
    CHECK(waitingList.getEntriesOf(1003).empty());
    CHECK(hasNotification(1003, "Confirmed"));
}

// AT-14B: accepting when the lot is full again keeps the same place
TEST_CASE_FIXTURE(SystemFixture, "AT-14B Keep queue position when the lot fills")
{
    WaitingListEntry* mona = store.getWaitingListEntries()[0];
    REQUIRE(waitingList.addToList(driver(1001), store.findArea(1)) != nullptr);
    REQUIRE(areas.receiveSensorUpdate(1, 29).success);
    REQUIRE(mona->getStatus() == "Offered");

    REQUIRE(areas.receiveSensorUpdate(1, 30).success);    // full again
    CHECK_FALSE(waitingList.confirmAcceptance(mona));
    CHECK(mona->getStatus() == "Waiting");
    CHECK(waitingList.getPosition(mona) == 1);
}

// AT-14C: the top user lets the offer expire -> removed, next user offered, can rejoin later
TEST_CASE_FIXTURE(SystemFixture, "AT-14C Expire an offer and advance the queue")
{
    WaitingListEntry* ahmed = waitingList.addToList(driver(1001), store.findArea(1));
    REQUIRE(ahmed != nullptr);
    REQUIRE(areas.receiveSensorUpdate(1, 29).success);    // Mona (first) is offered

    DateUtils::advanceClock(16);
    areas.receiveHeartbeatForAll();                       // sensors keep sending heartbeats
    waitingList.checkExpiredOffers();

    CHECK(waitingList.getEntriesOf(1003).empty());        // Mona removed
    CHECK(ahmed->getStatus() == "Offered");               // next user offered
    CHECK(hasNotification(1003, "expired"));

    // Lot full again -> Mona can rejoin as a new request with a new time
    REQUIRE(areas.receiveSensorUpdate(1, 30).success);
    WaitingListEntry* again = waitingList.addToList(driver(1003), store.findArea(1));
    REQUIRE(again != nullptr);
    CHECK(again->getRequestTime() == DateUtils::now());
}
