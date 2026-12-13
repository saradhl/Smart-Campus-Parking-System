#pragma once
#include <string>
#include <vector>

// FR-16: reports show parking occupancy for a date range, so every sensor update
// is kept as a record (time, area, occupied spaces).
// Added in the refined design: ParkingArea only keeps the latest count.
class OccupancyRecord {
private:
    std::string dateTime;
    int areaId;
    int occupiedSpaces;
    int totalCapacity;

public:
    OccupancyRecord(std::string dateTime,
        int areaId,
        int occupiedSpaces,
        int totalCapacity);

    std::string getDateTime() const;
    std::string getDate() const;
    int getAreaId() const;
    int getOccupiedSpaces() const;
    int getTotalCapacity() const;

    std::string toCSV() const;
    static OccupancyRecord* fromCSV(const std::vector<std::string>& fields);
};
