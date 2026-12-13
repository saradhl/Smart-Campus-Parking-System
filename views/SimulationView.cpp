#include "SimulationView.h"
#include "Input.h"
#include "../models/ParkingArea.h"
#include "../utils/DateUtils.h"
#include <iostream>
#include <vector>

SimulationView::SimulationView(AppContext* app, std::string dataFolder)
{
    this->app = app;
    this->dataFolder = dataFolder;
}

void SimulationView::show()
{
    while (true)
    {
        app->runScheduledChecks();
        Input::title("Test external systems (no real hardware in this prototype)");
        std::cout << "System time: " << DateUtils::now() << "\n";
        std::cout << "1. Parking sensors: send an occupancy update (FR-05)\n";
        std::cout << "2. Parking sensors: send a heartbeat (NFR-AVL-02)\n";
        std::cout << "3. Electronic gate: a vehicle arrives (FR-06)\n";
        std::cout << "4. University Identity System: switch on/off (now "
            << (app->identityService->isAvailable() ? "available" : "UNAVAILABLE") << ") (NFR-AVL-01)\n";
        std::cout << "5. Move the clock forward by minutes\n";
        std::cout << "6. Move the clock forward by days\n";
        std::cout << "7. Back to the real clock\n";
        std::cout << "0. Back\n";

        int choice = Input::readChoice("Choose: ", 0, 7);
        if (choice == 0)
        {
            return;
        }
        if (choice == 1)
        {
            sensorUpdate();
        }
        else if (choice == 2)
        {
            sensorHeartbeat();
        }
        else if (choice == 3)
        {
            gateRequest();
        }
        else if (choice == 4)
        {
            switchIdentitySystem();
        }
        else if (choice == 5)
        {
            DateUtils::advanceClock(Input::readChoice("Minutes: ", 1, 100000));
            std::cout << "System time is now " << DateUtils::now() << "\n";
        }
        else if (choice == 6)
        {
            DateUtils::advanceClock(Input::readChoice("Days: ", 1, 365) * 24 * 60);
            std::cout << "System time is now " << DateUtils::now() << "\n";
        }
        else if (choice == 7)
        {
            DateUtils::useRealClock();
            std::cout << "System time is now " << DateUtils::now() << "\n";
        }
        app->runScheduledChecks();
        app->store->save(dataFolder);
    }
}

// AT-05A: "Sensors report 23 occupied spaces for Lot A"
void SimulationView::sensorUpdate()
{
    std::vector<ParkingArea*> areas = app->parkingAreas->getAreas();
    for (size_t i = 0; i < areas.size(); i++)
    {
        std::cout << (i + 1) << ". " << areas[i]->getName() << " (capacity " << areas[i]->getTotalCapacity() << ")\n";
    }
    int choice = Input::readChoice("Area (0 = back): ", 0, (int)areas.size());
    if (choice == 0)
    {
        return;
    }
    int occupied = Input::readInt("Occupied spaces reported by the sensors: ");
    Input::showResult(app->parkingAreas->receiveSensorUpdate(areas[choice - 1]->getAreaId(), occupied));
}

void SimulationView::sensorHeartbeat()
{
    std::vector<ParkingArea*> areas = app->parkingAreas->getAreas();
    for (size_t i = 0; i < areas.size(); i++)
    {
        std::cout << (i + 1) << ". " << areas[i]->getName() << " (last heartbeat "
            << areas[i]->getLastHeartbeat() << ")\n";
    }
    std::cout << (areas.size() + 1) << ". All areas\n";
    int choice = Input::readChoice("Area (0 = back): ", 0, (int)areas.size() + 1);
    if (choice == 0)
    {
        return;
    }
    if (choice == (int)areas.size() + 1)
    {
        app->parkingAreas->receiveHeartbeatForAll();
        std::cout << "[OK] Heartbeat received from all areas.\n";
        return;
    }
    Input::showResult(app->parkingAreas->receiveHeartbeat(areas[choice - 1]->getAreaId()));
}

// Gate Permit Validation sequence: the gate asks, then opens or stays closed
void SimulationView::gateRequest()
{
    std::string plate = Input::readLine("Plate number at the gate: ");
    bool allowed = app->gate->validateEntry(plate);
    std::cout << "Gate result: " << (allowed ? "ALLOW - gate opens" : "DENY - gate stays closed") << "\n";
}

void SimulationView::switchIdentitySystem()
{
    app->identityService->setAvailable(!app->identityService->isAvailable());
    std::cout << "University Identity System is now "
        << (app->identityService->isAvailable() ? "available" : "UNAVAILABLE (sign-in is blocked, gates still work)") << "\n";
}
