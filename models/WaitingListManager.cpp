#include "WaitingListManager.h"
#include "Driver.h"
#include "ParkingArea.h"
#include "WaitingListEntry.h"
#include "Notification.h"
#include "../utils/DateUtils.h"
#include <algorithm>

namespace {
    // FR-13 ranking: lower priority level first, then earlier request, then earlier entry
    bool ranksHigher(WaitingListEntry* a, WaitingListEntry* b)
    {
        if (a->getPriorityLevel() != b->getPriorityLevel())
        {
            return a->getPriorityLevel() < b->getPriorityLevel();
        }
        if (a->getRequestTime() != b->getRequestTime())
        {
            return a->getRequestTime() < b->getRequestTime();
        }
        return a->getEntryId() < b->getEntryId();
    }
}

WaitingListManager::WaitingListManager(std::vector<WaitingListEntry*>* entries,
    std::vector<ParkingArea*>* areas,
    std::vector<Notification*>* notifications)
{
    this->offerTimeLimit = 15;
    this->entries = entries;
    this->areas = areas;
    this->notifications = notifications;
}

bool WaitingListManager::canJoin(Driver* driver, ParkingArea* area, std::string& reason) const
{
    if (driver == nullptr || area == nullptr)
    {
        reason = "Choose a valid parking area.";
        return false;
    }
    // UC-06 A2
    if (!area->isDataAvailable())
    {
        reason = "Parking availability cannot be confirmed right now (sensor data unavailable).";
        return false;
    }
    // UC-06 A1 / AT-12A
    if (area->getAvailableSpaces() > 0)
    {
        reason = area->getName() + " has " + std::to_string(area->getAvailableSpaces())
            + " free space(s), so you do not need to join the waiting list.";
        return false;
    }
    for (WaitingListEntry* entry : *entries)
    {
        if (entry->getDriverId() == driver->getUserId() && entry->getAreaId() == area->getAreaId())
        {
            reason = "You are already on the waiting list for " + area->getName() + ".";
            return false;
        }
    }
    reason = "";
    return true;
}

WaitingListEntry* WaitingListManager::addToList(Driver* driver, ParkingArea* area)
{
    std::string reason;
    if (!canJoin(driver, area, reason))
    {
        return nullptr;
    }
    WaitingListEntry* entry = driver->joinWaitingList(area);
    entries->push_back(entry);
    return entry;
}

void WaitingListManager::removeFromList(WaitingListEntry* entry)
{
    for (size_t i = 0; i < entries->size(); i++)
    {
        if ((*entries)[i] == entry)
        {
            entries->erase(entries->begin() + i);
            delete entry;
            return;
        }
    }
}

void WaitingListManager::checkAvailability(ParkingArea* area)
{
    // NFR-AVL-02: no offers while the area's sensor data is unavailable
    if (area == nullptr || !area->isDataAvailable())
    {
        return;
    }

    // One offer per free space that does not already have an open offer
    int freeSpaces = area->getAvailableSpaces() - countOpenOffers(area);
    while (freeSpaces > 0)
    {
        WaitingListEntry* next = getHighestRanked(area);
        if (next == nullptr)
        {
            return;
        }
        sendOffer(next);
        freeSpaces--;
    }
}

WaitingListEntry* WaitingListManager::getHighestRanked(ParkingArea* area) const
{
    for (WaitingListEntry* entry : getQueue(area))
    {
        if (entry->getStatus() == "Waiting")
        {
            return entry;
        }
    }
    return nullptr;
}

void WaitingListManager::sendOffer(WaitingListEntry* entry)
{
    if (entry == nullptr)
    {
        return;
    }
    entry->markOffered();
    ParkingArea* area = findArea(entry->getAreaId());
    std::string areaName = (area != nullptr) ? area->getName() : "the parking area";
    std::string deadline = DateUtils::addMinutes(entry->getOfferTime(), offerTimeLimit);
    notify(entry->getDriverId(), "A space is free in " + areaName + ". Accept within "
        + std::to_string(offerTimeLimit) + " minutes (until " + deadline.substr(11, 5)
        + "). The offer does not reserve a space.");
}

bool WaitingListManager::confirmAcceptance(WaitingListEntry* entry)
{
    if (entry == nullptr || entry->getStatus() != "Offered" || entry->isExpired(offerTimeLimit))
    {
        return false;
    }

    // FR-14: check availability again when the driver accepts
    ParkingArea* area = findArea(entry->getAreaId());
    if (area != nullptr && area->isDataAvailable() && area->getAvailableSpaces() > 0)
    {
        entry->accept();
        notify(entry->getDriverId(), "Confirmed: a space is free in " + area->getName()
            + ". You have been removed from the waiting list.");
        removeFromList(entry);
        return true;
    }

    // AT-14B: no space now -> keep the same place in the queue
    entry->returnToWaiting();
    return false;
}

void WaitingListManager::checkExpiredOffers()
{
    std::vector<ParkingArea*> affectedAreas;
    std::vector<WaitingListEntry*> copy = *entries;

    for (WaitingListEntry* entry : copy)
    {
        if (entry->isExpired(offerTimeLimit))
        {
            ParkingArea* area = findArea(entry->getAreaId());
            std::string areaName = (area != nullptr) ? area->getName() : "the parking area";
            notify(entry->getDriverId(), "Your offer for " + areaName
                + " expired, so you were removed from the waiting list. You can join again as a new request.");
            removeFromList(entry);
            if (area != nullptr && std::find(affectedAreas.begin(), affectedAreas.end(), area) == affectedAreas.end())
            {
                affectedAreas.push_back(area);
            }
        }
    }

    // AT-14C: offer the space to the next-ranked user
    for (ParkingArea* area : affectedAreas)
    {
        checkAvailability(area);
    }
}

std::vector<WaitingListEntry*> WaitingListManager::getQueue(ParkingArea* area) const
{
    std::vector<WaitingListEntry*> queue;
    if (area == nullptr)
    {
        return queue;
    }
    for (WaitingListEntry* entry : *entries)
    {
        if (entry->getAreaId() == area->getAreaId())
        {
            queue.push_back(entry);
        }
    }
    std::sort(queue.begin(), queue.end(), ranksHigher);
    return queue;
}

std::vector<WaitingListEntry*> WaitingListManager::getEntriesOf(int driverId) const
{
    std::vector<WaitingListEntry*> result;
    for (WaitingListEntry* entry : *entries)
    {
        if (entry->getDriverId() == driverId)
        {
            result.push_back(entry);
        }
    }
    return result;
}

int WaitingListManager::getPosition(WaitingListEntry* entry) const
{
    if (entry == nullptr)
    {
        return 0;
    }
    std::vector<WaitingListEntry*> queue = getQueue(findArea(entry->getAreaId()));
    for (size_t i = 0; i < queue.size(); i++)
    {
        if (queue[i] == entry)
        {
            return (int)i + 1;
        }
    }
    return 0;
}

int WaitingListManager::getOfferTimeLimit() const
{
    return offerTimeLimit;
}

ParkingArea* WaitingListManager::findArea(int areaId) const
{
    for (ParkingArea* area : *areas)
    {
        if (area->getAreaId() == areaId)
        {
            return area;
        }
    }
    return nullptr;
}

int WaitingListManager::countOpenOffers(ParkingArea* area) const
{
    int count = 0;
    for (WaitingListEntry* entry : *entries)
    {
        if (entry->getAreaId() == area->getAreaId() && entry->getStatus() == "Offered"
            && !entry->isExpired(offerTimeLimit))
        {
            count++;
        }
    }
    return count;
}

// Sequence diagram: WaitingListManager -> Notification.send()
void WaitingListManager::notify(int userId, std::string content)
{
    Notification* notification = new Notification(Notification::generateId(), userId, "Waiting list", content);
    notification->send();
    notifications->push_back(notification);
}
