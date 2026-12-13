#include "ParkingView.h"
#include "Input.h"
#include "../models/Driver.h"
#include "../models/ParkingArea.h"
#include "../models/WaitingListEntry.h"
#include "../utils/DateUtils.h"
#include <iostream>
#include <vector>

ParkingView::ParkingView(AppContext* app)
{
    this->app = app;
}

bool ParkingView::handle(User* user, std::string function)
{
    Driver* driver = dynamic_cast<Driver*>(user);

    if (function == "viewParkingAvailability")
    {
        viewAvailability(user);
    }
    else if (function == "joinWaitingList")
    {
        chooseAreaAndJoin(driver);
    }
    else if (function == "confirmAcceptance")
    {
        myWaitingList(driver);
    }
    else
    {
        return false;
    }
    return true;
}

void ParkingView::listAreas()
{
    std::vector<ParkingArea*> areas = app->parkingAreas->getAreas();
    for (size_t i = 0; i < areas.size(); i++)
    {
        std::cout << (i + 1) << ". " << areas[i]->getName() << ": " << app->parkingAreas->availabilityText(areas[i]) << "\n";
    }
}

// UC-05
void ParkingView::viewAvailability(User* user)
{
    Input::title("Parking availability");
    listAreas();
    std::vector<ParkingArea*> areas = app->parkingAreas->getAreas();
    int choice = Input::readChoice("Choose an area for details (0 = back): ", 0, (int)areas.size());
    if (choice == 0)
    {
        return;
    }
    ParkingArea* area = areas[choice - 1];
    std::cout << "Name: " << area->getName() << "\n";
    std::cout << "Total capacity: " << area->getTotalCapacity() << "\n";
    std::cout << "Available: " << app->parkingAreas->availabilityText(area) << "\n";

    // UC-05 A2: a full area offers the waiting list to drivers
    Driver* driver = dynamic_cast<Driver*>(user);
    if (driver != nullptr && area->isDataAvailable() && area->getAvailableSpaces() == 0)
    {
        if (Input::readYesNo("This area is full. Join its waiting list?"))
        {
            joinWaitingList(driver, area);
        }
    }
}

void ParkingView::chooseAreaAndJoin(Driver* driver)
{
    Input::title("Join a waiting list");
    listAreas();
    std::vector<ParkingArea*> areas = app->parkingAreas->getAreas();
    int choice = Input::readChoice("Choose an area (0 = back): ", 0, (int)areas.size());
    if (choice != 0)
    {
        joinWaitingList(driver, areas[choice - 1]);
    }
}

// UC-06 / AT-12A
void ParkingView::joinWaitingList(Driver* driver, ParkingArea* area)
{
    std::string reason;
    if (!app->waitingList->canJoin(driver, area, reason))
    {
        std::cout << "[!] " << reason << "\n";
        return;
    }
    WaitingListEntry* entry = app->waitingList->addToList(driver, area);
    std::cout << "[OK] You joined the waiting list for " << area->getName() << " at " << entry->getRequestTime()
        << ". Your place: " << app->waitingList->getPosition(entry) << ".\n";
}

// FR-14: see my requests and accept an offer
void ParkingView::myWaitingList(Driver* driver)
{
    Input::title("My waiting list");
    std::vector<WaitingListEntry*> entries = app->waitingList->getEntriesOf(driver->getUserId());
    if (entries.empty())
    {
        std::cout << "You are not on any waiting list.\n";
        return;
    }
    for (size_t i = 0; i < entries.size(); i++)
    {
        WaitingListEntry* entry = entries[i];
        ParkingArea* area = app->parkingAreas->findArea(entry->getAreaId());
        std::cout << (i + 1) << ". " << (area != nullptr ? area->getName() : "?") << " - place "
            << app->waitingList->getPosition(entry) << " - " << entry->getStatus()
            << " - requested " << entry->getRequestTime();
        if (entry->getStatus() == "Offered")
        {
            std::cout << " - OFFER: accept before "
                << DateUtils::addMinutes(entry->getOfferTime(), app->waitingList->getOfferTimeLimit()).substr(11);
        }
        std::cout << "\n";
    }

    int choice = Input::readChoice("Choose an offer to accept (0 = back): ", 0, (int)entries.size());
    if (choice == 0)
    {
        return;
    }
    WaitingListEntry* entry = entries[choice - 1];
    if (entry->getStatus() != "Offered")
    {
        std::cout << "[!] There is no offer for this request yet.\n";
        return;
    }
    if (entry->isExpired(app->waitingList->getOfferTimeLimit()))
    {
        std::cout << "[!] This offer has expired.\n";
        return;
    }

    ParkingArea* area = app->parkingAreas->findArea(entry->getAreaId());
    std::string areaName = (area != nullptr) ? area->getName() : "the area";
    if (app->waitingList->confirmAcceptance(entry))
    {
        // the entry was removed from the list (do not use it after this line)
        std::cout << "[OK] Confirmed: a space is free in " << areaName << ". You were removed from the waiting list.\n";
    }
    else
    {
        std::cout << "[!] No space is free in " << areaName << " right now. You keep your place ("
            << app->waitingList->getPosition(entry) << ") in the waiting list.\n";
    }
}
