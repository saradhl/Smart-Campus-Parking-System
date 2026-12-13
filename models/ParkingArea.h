#pragma once
#include <string>
#include <vector>

class WaitingListManager;

// FR-05 / NFR-AVL-02: one parking area (lot). One ParkingArea object = one lot.
// Its data comes from the external Parking Sensor System.
class ParkingArea {
private:
    int areaId;
    std::string name;
    int totalCapacity;
    int availableSpaces;
    std::string lastHeartbeat;               // "YYYY-MM-DD HH:MM:SS", "" = never received
    WaitingListManager* waitingListManager;  // WaitingListManager 1 -- 1..* ParkingArea ("monitors")

public:
    ParkingArea(int areaId,
        std::string name,
        int totalCapacity,
        int availableSpaces);

    // Waiting List Offer sequence: sensor update -> updateAvailableSpaces(count)
    // -> WaitingListManager.checkAvailability(this area)
    void updateAvailableSpaces(int count);
    // NFR-AVL-02: false when no heartbeat for more than 10 minutes
    bool isDataAvailable() const;
    int getAvailableSpaces() const;
    void recordHeartbeat();

    int getAreaId() const;
    std::string getName() const;
    int getTotalCapacity() const;
    std::string getLastHeartbeat() const;
    void setWaitingListManager(WaitingListManager* manager);

    std::string toCSV() const;
    static ParkingArea* fromCSV(const std::vector<std::string>& fields);
};
