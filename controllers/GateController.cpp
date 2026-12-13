#include "GateController.h"
#include "VehicleController.h"
#include "../models/SecurityOfficer.h"
#include "../models/Vehicle.h"
#include "../models/Permit.h"

GateController::GateController(DataStore* store)
{
    this->store = store;
}

bool GateController::validateEntry(std::string plateNumber)
{
    Vehicle* vehicle = store->findVehicleByPlate(VehicleController::normalizePlate(plateNumber));
    if (vehicle == nullptr)
    {
        return false;   // unknown vehicle -> Deny
    }
    Permit* permit = vehicle->getActivePermit();
    return permit != nullptr && permit->getValidationRequest();
}

std::string GateController::checkPermitStatus(SecurityOfficer* officer, std::string plateNumber)
{
    if (officer == nullptr || !officer->hasAccess("checkPermitStatus"))
    {
        return "Access denied";
    }
    Vehicle* vehicle = store->findVehicleByPlate(VehicleController::normalizePlate(plateNumber));
    return officer->checkPermitStatus(vehicle);
}
