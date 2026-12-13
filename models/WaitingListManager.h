#pragma once
#include <string>
#include <vector>

class Driver;
class ParkingArea;
class WaitingListEntry;
class Notification;

// FR-12 / FR-13 / FR-14: keeps one queue per parking area and sends offers.
// Follows the "Waiting List Offer" sequence diagram.
class WaitingListManager {
private:
    int offerTimeLimit;                          // FR-14: 15 minutes
    std::vector<WaitingListEntry*>* entries;     // manages 0..* entries
    std::vector<ParkingArea*>* areas;            // monitors 1..* areas
    std::vector<Notification*>* notifications;   // offers are in-app notifications (FR-15)

    ParkingArea* findArea(int areaId) const;
    int countOpenOffers(ParkingArea* area) const;
    void notify(int userId, std::string content);

public:
    WaitingListManager(std::vector<WaitingListEntry*>* entries,
        std::vector<ParkingArea*>* areas,
        std::vector<Notification*>* notifications);

    // FR-12: join only when the area is full (and its sensor data is available)
    WaitingListEntry* addToList(Driver* driver, ParkingArea* area);
    bool canJoin(Driver* driver, ParkingArea* area, std::string& reason) const;
    void removeFromList(WaitingListEntry* entry);

    // Called by ParkingArea after every sensor update. Decided in Phase 3: returns void,
    // because the manager itself decides whether to send offers.
    void checkAvailability(ParkingArea* area);
    // FR-13: disability (approved) -> faculty/staff -> students, then earliest request
    WaitingListEntry* getHighestRanked(ParkingArea* area) const;
    void sendOffer(WaitingListEntry* entry);
    // FR-14: checks availability again; true = confirmed and removed from the list
    bool confirmAcceptance(WaitingListEntry* entry);
    // FR-14: removes expired offers and offers the space to the next user
    void checkExpiredOffers();

    // For the screens
    std::vector<WaitingListEntry*> getQueue(ParkingArea* area) const;   // in rank order
    std::vector<WaitingListEntry*> getEntriesOf(int driverId) const;
    int getPosition(WaitingListEntry* entry) const;                     // 1 = first
    int getOfferTimeLimit() const;
};
