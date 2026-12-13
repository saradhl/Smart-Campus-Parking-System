#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"
#include "../utils/Result.h"

class ParkingArea;
class WaitingListManager;

// FR-05 / NFR-AVL-02 / UC-05: receives the data sent by the external Parking Sensor System
// and gives the screens the availability of each parking area.
class ParkingAreaController {
private:
    DataStore* store;

public:
    ParkingAreaController(DataStore* store);

    // Connects every area to the waiting list (WaitingListManager "monitors" ParkingArea)
    void connectWaitingList(WaitingListManager* manager);

    // What the sensor system sends us. AT-05A: "sensors report 23 occupied spaces"
    Result receiveSensorUpdate(int areaId, int occupiedSpaces);
    Result receiveHeartbeat(int areaId);
    void receiveHeartbeatForAll();

    std::vector<ParkingArea*> getAreas() const;
    ParkingArea* findArea(int areaId) const;
    // "7 of 30 free", "Full (0 of 30 free)" or "Data unavailable"
    std::string availabilityText(ParkingArea* area) const;
};
