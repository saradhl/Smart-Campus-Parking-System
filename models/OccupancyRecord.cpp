#include "OccupancyRecord.h"
#include "../utils/CsvUtils.h"

OccupancyRecord::OccupancyRecord(std::string dateTime,
    int areaId,
    int occupiedSpaces,
    int totalCapacity)
{
    this->dateTime = dateTime;
    this->areaId = areaId;
    this->occupiedSpaces = occupiedSpaces;
    this->totalCapacity = totalCapacity;
}

std::string OccupancyRecord::getDateTime() const
{
    return dateTime;
}

std::string OccupancyRecord::getDate() const
{
    return dateTime.substr(0, 10);
}

int OccupancyRecord::getAreaId() const
{
    return areaId;
}

int OccupancyRecord::getOccupiedSpaces() const
{
    return occupiedSpaces;
}

int OccupancyRecord::getTotalCapacity() const
{
    return totalCapacity;
}

// dateTime,areaId,occupiedSpaces,totalCapacity
std::string OccupancyRecord::toCSV() const
{
    return CsvUtils::join({ dateTime, CsvUtils::fromInt(areaId), CsvUtils::fromInt(occupiedSpaces),
        CsvUtils::fromInt(totalCapacity) });
}

OccupancyRecord* OccupancyRecord::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 4)
    {
        return nullptr;
    }
    return new OccupancyRecord(fields[0], CsvUtils::toInt(fields[1]), CsvUtils::toInt(fields[2]),
        CsvUtils::toInt(fields[3]));
}
