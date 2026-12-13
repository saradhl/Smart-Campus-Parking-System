#include "ParkingAdministrator.h"
#include "Permit.h"
#include "Vehicle.h"
#include "ViolationType.h"
#include "../utils/CsvUtils.h"

ParkingAdministrator::ParkingAdministrator(int userId,
    std::string name,
    std::string employeeNumber)
    : User(userId, name, "ParkingAdministrator")
{
    this->employeeNumber = employeeNumber;
}

// FR-01: functions a parking administrator may use
// FR-16: the Parking Administrator can view reports
bool ParkingAdministrator::hasAccess(std::string function) const
{
    return function == "approvePermit"
        || function == "rejectPermit"
        || function == "reviewDisabilityProof"
        || function == "issueVisitorPermit"
        || function == "createViolationType"
        || function == "updateViolationType"
        || function == "viewReport"
        || function == "viewParkingAvailability";
}

// FR-04: approve a pending permit application
void ParkingAdministrator::approvePermit(Permit* permit)
{
    if (permit != nullptr)
    {
        permit->approveApplication();
    }
}

// FR-04 / AT-04B: a rejection must include a reason
void ParkingAdministrator::rejectPermit(Permit* permit, std::string reason)
{
    if (permit != nullptr && !CsvUtils::trim(reason).empty())
    {
        permit->rejectApplication(reason);
    }
}

// FR-04 / UC-03 A2: missing or invalid disability proof means the application is rejected
void ParkingAdministrator::reviewDisabilityProof(Permit* permit, bool approved)
{
    if (permit != nullptr && !approved)
    {
        permit->rejectApplication("Disability-priority proof is missing or invalid");
    }
}

// FR-03 / UC-04: a visitor permit is valid for one day and is issued already Approved
// (Parking Permit state diagram: issueVisitorPermit() [valid for only 1 day] -> Approved)
Permit* ParkingAdministrator::issueVisitorPermit(Vehicle* visitorVehicle, std::string day)
{
    if (visitorVehicle == nullptr)
    {
        return nullptr;
    }
    Permit* permit = new Permit(Permit::generateId(), "Visitor", day, day, visitorVehicle->getVehicleId(), 0);
    permit->approveApplication();
    return permit;
}

ViolationType* ParkingAdministrator::createViolationType(std::string name,
    std::string description,
    double amount)
{
    return new ViolationType(ViolationType::generateId(), name, description, amount);
}

void ParkingAdministrator::updateViolationType(ViolationType* type, double amount)
{
    if (type != nullptr)
    {
        type->updateAmount(amount);
    }
}

std::string ParkingAdministrator::getEmployeeNumber() const
{
    return employeeNumber;
}

// userId,role,name,employeeNumber
std::string ParkingAdministrator::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(getUserId()), getRole(), getName(), employeeNumber });
}
