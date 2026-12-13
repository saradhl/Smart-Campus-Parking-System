#include "ViolationController.h"
#include "VehicleController.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/Vehicle.h"
#include "../models/ViolationType.h"
#include "../models/Violation.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

ViolationController::ViolationController(DataStore* store, NotificationController* notifications)
{
    this->store = store;
    this->notifications = notifications;
}

Result ViolationController::createType(ParkingAdministrator* admin, std::string name, std::string description,
    double amount)
{
    if (admin == nullptr || !admin->hasAccess("createViolationType"))
    {
        return Result::fail("Access denied.");
    }
    name = CsvUtils::trim(name);
    if (name.empty())
    {
        return Result::fail("The violation type needs a name.");
    }
    if (amount <= 0)
    {
        return Result::fail("The fine amount must be more than 0.");
    }
    for (ViolationType* type : store->getViolationTypes())
    {
        if (type->getName() == name)
        {
            return Result::fail("A violation type with this name already exists.");
        }
    }

    ViolationType* type = admin->createViolationType(name, CsvUtils::trim(description), amount);
    store->getViolationTypes().push_back(type);
    return Result::ok("Violation type \"" + name + "\" created with a fine of "
        + CsvUtils::fromDouble(amount) + " EGP.");
}

Result ViolationController::updateType(ParkingAdministrator* admin, ViolationType* type, double amount)
{
    if (admin == nullptr || !admin->hasAccess("updateViolationType"))
    {
        return Result::fail("Access denied.");
    }
    if (type == nullptr)
    {
        return Result::fail("Choose a violation type.");
    }
    if (amount <= 0)
    {
        return Result::fail("The fine amount must be more than 0.");
    }
    admin->updateViolationType(type, amount);
    return Result::ok("\"" + type->getName() + "\" now has a fine of " + CsvUtils::fromDouble(amount)
        + " EGP for violations recorded from now on.");
}

std::vector<ViolationType*> ViolationController::getTypes() const
{
    return store->getViolationTypes();
}

Result ViolationController::recordViolation(SecurityOfficer* officer, std::string plateNumber, ViolationType* type,
    std::string dateTime)
{
    if (officer == nullptr || !officer->hasAccess("recordViolation"))
    {
        return Result::fail("Access denied.");
    }
    plateNumber = VehicleController::normalizePlate(plateNumber);
    if (plateNumber.empty() || type == nullptr)
    {
        return Result::fail("Plate number and violation type are required.");
    }
    if (dateTime.empty())
    {
        dateTime = DateUtils::now();
    }
    if (!DateUtils::isValidDateTime(dateTime) || dateTime > DateUtils::now())
    {
        return Result::fail("Use a date and time that is not in the future (YYYY-MM-DD HH:MM:SS).");
    }

    // Violation and Appeal sequence: recordViolation -> calculateFine()
    Violation* violation = officer->recordViolation(plateNumber, type, dateTime);

    // FR-07: link to the owner's account, or mark it Unregistered Vehicle
    Vehicle* vehicle = store->findVehicleByPlate(plateNumber);
    std::string fine = CsvUtils::fromDouble(violation->getFineAmount()) + " EGP";
    std::string message;
    if (vehicle != nullptr && vehicle->getOwnerId() != 0)
    {
        violation->linkToVehicle(vehicle->getVehicleId(), vehicle->getOwnerId());
        notifications->notify(vehicle->getOwnerId(), "Violation", "A violation was recorded for " + plateNumber
            + ": " + type->getName() + " on " + dateTime + ". Fine: " + fine
            + ". You can appeal within 7 days. (No payment is processed by this system.)");
        message = "Violation #" + std::to_string(violation->getViolationId()) + " recorded and linked to the owner. Fine: " + fine + ".";
    }
    else
    {
        violation->markUnregisteredVehicle();
        message = "Violation #" + std::to_string(violation->getViolationId())
            + " recorded as Unregistered Vehicle (no linked account). Fine: " + fine + ".";
    }
    store->getViolations().push_back(violation);
    return Result::ok(message);
}

std::vector<Violation*> ViolationController::getViolationsOf(Driver* driver) const
{
    if (driver == nullptr)
    {
        return std::vector<Violation*>();
    }
    return driver->viewViolations(store->getViolations());
}

void ViolationController::closeExpiredAppealWindows()
{
    for (Violation* violation : store->getViolations())
    {
        violation->appealWindowExpires();
    }
}
