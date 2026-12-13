#pragma once
#include "../storage/DataStore.h"
#include "../services/IdentityService.h"
#include "../models/WaitingListManager.h"
#include "AuthController.h"
#include "NotificationController.h"
#include "VehicleController.h"
#include "PermitController.h"
#include "GateController.h"
#include "ParkingAreaController.h"
#include "ViolationController.h"
#include "AppealController.h"
#include "ReportController.h"

// Groups the parts of the system that the views need, so each view gets one pointer.
// main.cpp creates every part and fills this struct.
struct AppContext {
    DataStore* store;
    IdentityService* identityService;
    AuthController* auth;
    NotificationController* notifications;
    VehicleController* vehicles;
    PermitController* permits;
    GateController* gate;
    ParkingAreaController* parkingAreas;
    WaitingListManager* waitingList;
    ViolationController* violations;
    AppealController* appeals;
    ReportController* reports;

    // Time-based rules, checked before every screen:
    // expired permits, closed appeal windows, overdue appeals (NFR-SLA-01), expired offers (FR-14)
    void runScheduledChecks();
};
