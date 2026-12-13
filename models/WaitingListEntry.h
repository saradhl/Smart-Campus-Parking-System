#pragma once
#include <string>
#include <vector>

// FR-12 / FR-13 / FR-14: one driver's request in one parking area's waiting list
class WaitingListEntry {
private:
    int entryId;
    std::string requestTime;   // FR-12: submission time "YYYY-MM-DD HH:MM:SS"
    int priorityLevel;         // FR-13: 1 = approved disability, 2 = faculty/staff, 3 = student
    std::string status;        // "Waiting", "Offered", "Accepted"
    std::string offerTime;     // when the current offer was sent
    int driverId;
    int areaId;

    static int nextId;

public:
    WaitingListEntry(int entryId,
        int driverId,
        int areaId,
        std::string requestTime,
        int priorityLevel);

    void markOffered();
    void accept();
    bool isExpired(int timeLimit) const;   // timeLimit in minutes
    // FR-14 / AT-14B: no space when accepting -> back to Waiting at the SAME place
    void returnToWaiting();

    int getEntryId() const;
    std::string getRequestTime() const;
    int getPriorityLevel() const;
    std::string getStatus() const;
    std::string getOfferTime() const;
    int getDriverId() const;
    int getAreaId() const;

    std::string toCSV() const;
    static WaitingListEntry* fromCSV(const std::vector<std::string>& fields);

    static int generateId();
    static void registerId(int usedId);
};
