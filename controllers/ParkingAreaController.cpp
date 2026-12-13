#include "ParkingAreaController.h"
#include "../models/ParkingArea.h"
#include "../models/OccupancyRecord.h"
#include "../utils/DateUtils.h"

ParkingAreaController::ParkingAreaController(DataStore* store)
{
    this->store = store;
}

void ParkingAreaController::connectWaitingList(WaitingListManager* manager)
{
    for (ParkingArea* area : store->getParkingAreas())
    {
        area->setWaitingListManager(manager);
    }
}

Result ParkingAreaController::receiveSensorUpdate(int areaId, int occupiedSpaces)
{
    ParkingArea* area = store->findArea(areaId);
    if (area == nullptr)
    {
        return Result::fail("Unknown parking area.");
    }
    if (occupiedSpaces < 0 || occupiedSpaces > area->getTotalCapacity())
    {
        return Result::fail("Occupied spaces must be between 0 and " + std::to_string(area->getTotalCapacity()) + ".");
    }

    // Kept for the occupancy report (FR-16)
    store->getOccupancyRecords().push_back(
        new OccupancyRecord(DateUtils::now(), areaId, occupiedSpaces, area->getTotalCapacity()));

    // FR-05; inside, the area asks the waiting list to check for offers (FR-14)
    area->updateAvailableSpaces(area->getTotalCapacity() - occupiedSpaces);
    return Result::ok(area->getName() + " now shows " + availabilityText(area) + ".");
}

Result ParkingAreaController::receiveHeartbeat(int areaId)
{
    ParkingArea* area = store->findArea(areaId);
    if (area == nullptr)
    {
        return Result::fail("Unknown parking area.");
    }
    area->recordHeartbeat();
    return Result::ok("Heartbeat received from " + area->getName() + ".");
}

void ParkingAreaController::receiveHeartbeatForAll()
{
    for (ParkingArea* area : store->getParkingAreas())
    {
        area->recordHeartbeat();
    }
}

std::vector<ParkingArea*> ParkingAreaController::getAreas() const
{
    return store->getParkingAreas();
}

ParkingArea* ParkingAreaController::findArea(int areaId) const
{
    return store->findArea(areaId);
}

std::string ParkingAreaController::availabilityText(ParkingArea* area) const
{
    if (area == nullptr)
    {
        return "";
    }
    // NFR-AVL-02 / UC-05 A1
    if (!area->isDataAvailable())
    {
        return "Data unavailable";
    }
    std::string counts = std::to_string(area->getAvailableSpaces()) + " of "
        + std::to_string(area->getTotalCapacity()) + " free";
    // UC-05 A2
    if (area->getAvailableSpaces() == 0)
    {
        return "Full (" + counts + ")";
    }
    return counts;
}
