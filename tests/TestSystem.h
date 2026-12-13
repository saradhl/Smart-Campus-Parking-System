#pragma once
#include <string>
#include "../storage/DataStore.h"
#include "../services/IdentityService.h"
#include "../models/User.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/AppealOfficer.h"
#include "../models/UniversityManagement.h"
#include "../models/Vehicle.h"
#include "../models/Permit.h"
#include "../models/ViolationType.h"
#include "../models/Violation.h"
#include "../models/Appeal.h"
#include "../models/ParkingArea.h"
#include "../models/WaitingListEntry.h"
#include "../models/WaitingListManager.h"
#include "../models/Notification.h"
#include "../models/OccupancyRecord.h"
#include "../controllers/AuthController.h"
#include "../controllers/NotificationController.h"
#include "../controllers/VehicleController.h"
#include "../controllers/PermitController.h"
#include "../controllers/GateController.h"
#include "../controllers/ParkingAreaController.h"
#include "../controllers/ViolationController.h"
#include "../controllers/AppealController.h"
#include "../controllers/ReportController.h"
#include "../utils/DateUtils.h"

// The whole system with the sample data, in memory (no files),
// and the clock frozen at Sunday 2026-12-13 10:00:00 so every test gives the same result.
struct SystemFixture {
    DataStore store;
    IdentityService identity;
    NotificationController notifications;
    AuthController auth;
    VehicleController vehicles;
    PermitController permits;
    GateController gate;
    ParkingAreaController areas;
    WaitingListManager waitingList;
    ViolationController violations;
    AppealController appeals;
    ReportController reports;

    SystemFixture()
        : notifications(&store), auth(&identity, &store.getUsers()), vehicles(&store),
        permits(&store, &notifications), gate(&store), areas(&store),
        waitingList(&store.getWaitingListEntries(), &store.getParkingAreas(), &store.getNotifications()),
        violations(&store, &notifications), appeals(&store, &notifications), reports(&store)
    {
        DateUtils::setClock("2026-12-13 10:00:00");
        store.seedSampleData();
        for (User* user : store.getUsers())
        {
            identity.addAccount(user->getUserId(), "1234");
        }
        areas.connectWaitingList(&waitingList);
        areas.receiveHeartbeatForAll();
    }

    ~SystemFixture()
    {
        DateUtils::useRealClock();
    }

    Driver* driver(int userId)
    {
        return store.findDriver(userId);
    }

    ParkingAdministrator* admin()
    {
        return dynamic_cast<ParkingAdministrator*>(store.findUser(2001));
    }

    SecurityOfficer* officer()
    {
        return dynamic_cast<SecurityOfficer*>(store.findUser(3001));
    }

    AppealOfficer* appealOfficer()
    {
        return dynamic_cast<AppealOfficer*>(store.findUser(4001));
    }

    Semester semester(std::string name)
    {
        for (const Semester& s : permits.getOpenSemesters())
        {
            if (s.name == name)
            {
                return s;
            }
        }
        return Semester{ "", "", "" };
    }

    bool hasNotification(int userId, std::string textPart)
    {
        for (Notification* n : store.getNotifications())
        {
            if (n->getRecipientId() == userId && n->getContent().find(textPart) != std::string::npos)
            {
                return true;
            }
        }
        return false;
    }

    // Adds a full parking area with its own (empty) waiting list
    ParkingArea* addFullArea(int areaId, int capacity)
    {
        ParkingArea* area = new ParkingArea(areaId, "Test Lot " + std::to_string(areaId), capacity, 0);
        area->setWaitingListManager(&waitingList);
        area->recordHeartbeat();
        store.getParkingAreas().push_back(area);
        return area;
    }

    Driver* addDriver(int userId, std::string role, bool approvedDisability, std::string proof)
    {
        Driver* d = new Driver(userId, "Driver " + std::to_string(userId), role, approvedDisability, proof);
        store.getUsers().push_back(d);
        return d;
    }
};
