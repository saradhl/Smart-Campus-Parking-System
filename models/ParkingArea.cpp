#include "ParkingArea.h"
#include "WaitingListManager.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

ParkingArea::ParkingArea(int areaId,
    std::string name,
    int totalCapacity,
    int availableSpaces)
{
    this->areaId = areaId;
    this->name = name;
    this->totalCapacity = totalCapacity;
    this->availableSpaces = availableSpaces;
    this->lastHeartbeat = "";
    this->waitingListManager = nullptr;
}

void ParkingArea::updateAvailableSpaces(int count)
{
    if (count < 0)
    {
        count = 0;
    }
    if (count > totalCapacity)
    {
        count = totalCapacity;
    }
    availableSpaces = count;

    // A new update also shows that the sensors are working
    recordHeartbeat();

    // FR-14: let the waiting list decide whether to send an offer
    if (waitingListManager != nullptr)
    {
        waitingListManager->checkAvailability(this);
    }
}

// NFR-AVL-02: more than 10 minutes (two missed heartbeats) -> "Data unavailable"
bool ParkingArea::isDataAvailable() const
{
    if (lastHeartbeat.empty())
    {
        return false;
    }
    return DateUtils::secondsBetween(lastHeartbeat, DateUtils::now()) <= 10 * 60;
}

int ParkingArea::getAvailableSpaces() const
{
    return availableSpaces;
}

void ParkingArea::recordHeartbeat()
{
    lastHeartbeat = DateUtils::now();
}

int ParkingArea::getAreaId() const
{
    return areaId;
}

std::string ParkingArea::getName() const
{
    return name;
}

int ParkingArea::getTotalCapacity() const
{
    return totalCapacity;
}

std::string ParkingArea::getLastHeartbeat() const
{
    return lastHeartbeat;
}

void ParkingArea::setWaitingListManager(WaitingListManager* manager)
{
    this->waitingListManager = manager;
}

// areaId,name,totalCapacity,availableSpaces,lastHeartbeat
std::string ParkingArea::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(areaId), name, CsvUtils::fromInt(totalCapacity),
        CsvUtils::fromInt(availableSpaces), lastHeartbeat });
}

ParkingArea* ParkingArea::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 5)
    {
        return nullptr;
    }
    ParkingArea* area = new ParkingArea(CsvUtils::toInt(fields[0]), fields[1],
        CsvUtils::toInt(fields[2]), CsvUtils::toInt(fields[3]));
    area->lastHeartbeat = fields[4];
    return area;
}
