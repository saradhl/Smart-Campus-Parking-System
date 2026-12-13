#include "WaitingListEntry.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

int WaitingListEntry::nextId = 1;

WaitingListEntry::WaitingListEntry(int entryId,
    int driverId,
    int areaId,
    std::string requestTime,
    int priorityLevel)
{
    this->entryId = entryId;
    this->driverId = driverId;
    this->areaId = areaId;
    this->requestTime = requestTime;
    this->priorityLevel = priorityLevel;
    this->status = "Waiting";
    this->offerTime = "";
    registerId(entryId);
}

void WaitingListEntry::markOffered()
{
    status = "Offered";
    offerTime = DateUtils::now();
}

void WaitingListEntry::accept()
{
    if (status == "Offered")
    {
        status = "Accepted";
    }
}

// FR-14: the driver must accept within timeLimit minutes (15)
bool WaitingListEntry::isExpired(int timeLimit) const
{
    if (status != "Offered")
    {
        return false;
    }
    return DateUtils::secondsBetween(offerTime, DateUtils::now()) > (long long)timeLimit * 60;
}

void WaitingListEntry::returnToWaiting()
{
    status = "Waiting";
    offerTime = "";
}

int WaitingListEntry::getEntryId() const
{
    return entryId;
}

std::string WaitingListEntry::getRequestTime() const
{
    return requestTime;
}

int WaitingListEntry::getPriorityLevel() const
{
    return priorityLevel;
}

std::string WaitingListEntry::getStatus() const
{
    return status;
}

std::string WaitingListEntry::getOfferTime() const
{
    return offerTime;
}

int WaitingListEntry::getDriverId() const
{
    return driverId;
}

int WaitingListEntry::getAreaId() const
{
    return areaId;
}

// entryId,driverId,areaId,requestTime,priorityLevel,status,offerTime
std::string WaitingListEntry::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(entryId), CsvUtils::fromInt(driverId),
        CsvUtils::fromInt(areaId), requestTime, CsvUtils::fromInt(priorityLevel), status, offerTime });
}

WaitingListEntry* WaitingListEntry::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 7)
    {
        return nullptr;
    }
    WaitingListEntry* entry = new WaitingListEntry(CsvUtils::toInt(fields[0]), CsvUtils::toInt(fields[1]),
        CsvUtils::toInt(fields[2]), fields[3], CsvUtils::toInt(fields[4]));
    entry->status = fields[5];
    entry->offerTime = fields[6];
    return entry;
}

int WaitingListEntry::generateId()
{
    return nextId++;
}

void WaitingListEntry::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
