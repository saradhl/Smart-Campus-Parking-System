#include "doctest.h"
#include "TestSystem.h"

// AT-07A: plate, type, date and time are saved and the violation is linked to U1
TEST_CASE_FIXTURE(SystemFixture, "AT-07A Record a violation for a registered vehicle")
{
    ViolationType* type = store.findViolationType(1);
    CHECK(violations.recordViolation(officer(), "ABC-123", type, "2026-12-13 09:30:00").success);

    Violation* v = store.getViolations().back();
    CHECK(v->getPlateNumber() == "ABC-123");
    CHECK(v->getType() == type);
    CHECK(v->getDateTime() == "2026-12-13 09:30:00");
    CHECK(v->getOwnerId() == 1001);
    CHECK(v->getStatus() == "Registered");
}

// AT-07B: a plate that is not in the registry -> Unregistered Vehicle, no account
TEST_CASE_FIXTURE(SystemFixture, "AT-07B Record an unregistered vehicle violation")
{
    CHECK(violations.recordViolation(officer(), "ZZZ-000", store.findViolationType(1), "2026-12-13 09:30:00").success);

    Violation* v = store.getViolations().back();
    CHECK(v->getStatus() == "Unregistered");
    CHECK(v->getOwnerId() == 0);
    CHECK(v->getVehicleId() == 0);
}

// AT-08A: registered and unregistered plates both show the configured 200 EGP
TEST_CASE_FIXTURE(SystemFixture, "AT-08A Calculate and display the configured fine")
{
    ViolationType* type = store.findViolationType(1);
    REQUIRE(type->getAmount() == doctest::Approx(200));

    REQUIRE(violations.recordViolation(officer(), "ABC-123", type, "").success);
    CHECK(store.getViolations().back()->getFineAmount() == doctest::Approx(200));
    REQUIRE(violations.recordViolation(officer(), "ZZZ-000", type, "").success);
    CHECK(store.getViolations().back()->getFineAmount() == doctest::Approx(200));
}

// AT-09A: a new amount applies only to violations recorded after the change
TEST_CASE_FIXTURE(SystemFixture, "AT-09A Configure a fine for subsequent violations")
{
    REQUIRE(violations.createType(admin(), "Double parking", "Two spaces used", 200).success);
    ViolationType* type = store.getViolationTypes().back();

    REQUIRE(violations.recordViolation(officer(), "ABC-123", type, "").success);
    Violation* first = store.getViolations().back();

    REQUIRE(violations.updateType(admin(), type, 250).success);
    REQUIRE(violations.recordViolation(officer(), "XYZ-789", type, "").success);
    Violation* second = store.getViolations().back();

    CHECK(first->getFineAmount() == doctest::Approx(200));
    CHECK(second->getFineAmount() == doctest::Approx(250));
}

// AT-10A: violation on the 1st, appeal on the 8th with evidence
TEST_CASE_FIXTURE(SystemFixture, "AT-10A Submit and view a timely appeal")
{
    DateUtils::setClock("2026-12-01 10:00:00");
    REQUIRE(violations.recordViolation(officer(), "ABC-123", store.findViolationType(1), "2026-12-01 09:00:00").success);
    Violation* v = store.getViolations().back();

    DateUtils::setClock("2026-12-08 12:00:00");
    CHECK(appeals.submitAppeal(driver(1001), v, "photo_of_valid_permit.jpg").success);

    Appeal* appeal = store.findAppealForViolation(v->getViolationId());
    REQUIRE(appeal != nullptr);
    CHECK(appeal->getEvidence() == "photo_of_valid_permit.jpg");
    CHECK(driver(1001)->viewAppealStatus(appeal) == "Pending (under review)");
}

// AT-10B: on the 9th it is too late; U2 cannot appeal U1's violation
TEST_CASE_FIXTURE(SystemFixture, "AT-10B Block late and unrelated appeals")
{
    DateUtils::setClock("2026-12-01 10:00:00");
    REQUIRE(violations.recordViolation(officer(), "ABC-123", store.findViolationType(1), "2026-12-01 09:00:00").success);
    Violation* v = store.getViolations().back();
    size_t appealsBefore = store.getAppeals().size();

    DateUtils::setClock("2026-12-09 12:00:00");
    CHECK_FALSE(appeals.submitAppeal(driver(1001), v, "late evidence").success);

    DateUtils::setClock("2026-12-03 12:00:00");
    CHECK_FALSE(appeals.submitAppeal(driver(1003), v, "not my car").success);

    CHECK(store.getAppeals().size() == appealsBefore);
}

// AT-11A: acceptance needs a reason; accepting cancels the fine
TEST_CASE_FIXTURE(SystemFixture, "AT-11A Accept an appeal and cancel its fine")
{
    Violation* v = store.findViolation(1);   // ABC-123, 2 days ago
    REQUIRE(appeals.submitAppeal(driver(1001), v, "receipt.pdf").success);
    Appeal* appeal = store.findAppealForViolation(1);
    REQUIRE(v->isFineActive());

    CHECK_FALSE(appeals.decide(appealOfficer(), appeal, true, "").success);
    CHECK(appeal->getStatus() == "Pending");

    CHECK(appeals.decide(appealOfficer(), appeal, true, "Permit was valid").success);
    CHECK(appeal->getStatus() == "Accepted");
    CHECK(appeal->getDecisionReason() == "Permit was valid");
    CHECK_FALSE(v->isFineActive());
    CHECK(v->getStatus() == "Appeal accepted");
}

// AT-11B: rejecting saves the reason and keeps the fine active
TEST_CASE_FIXTURE(SystemFixture, "AT-11B Reject an appeal and keep its fine active")
{
    Violation* v = store.findViolation(1);
    REQUIRE(appeals.submitAppeal(driver(1001), v, "receipt.pdf").success);
    Appeal* appeal = store.findAppealForViolation(1);

    CHECK(appeals.decide(appealOfficer(), appeal, false, "No valid permit that day").success);
    CHECK(appeal->getStatus() == "Rejected");
    CHECK(appeal->getDecisionReason() == "No valid permit that day");
    CHECK(v->isFineActive());
    CHECK(v->getStatus() == "Appeal rejected");
}

// AT-15B: undecided after 5 working days (Sunday to Thursday) -> one in-app reminder
TEST_CASE_FIXTURE(SystemFixture, "AT-15B Remind the Appeals Officer about an undecided appeal")
{
    REQUIRE(appeals.submitAppeal(driver(1001), store.findViolation(1), "receipt.pdf").success);   // Sunday 13th

    DateUtils::setClock("2026-12-17 10:00:00");   // Thursday: 4 working days
    appeals.sendOverdueReminders();
    CHECK_FALSE(hasNotification(4001, "Reminder"));

    DateUtils::setClock("2026-12-20 10:00:00");   // next Sunday: 5 working days
    appeals.sendOverdueReminders();
    appeals.sendOverdueReminders();
    int reminders = 0;
    for (Notification* n : store.getNotifications())
    {
        if (n->getRecipientId() == 4001 && n->getType() == "Reminder")
        {
            reminders++;
        }
    }
    CHECK(reminders == 1);
}
