#include "Driver.h"
#include "Vehicle.h"
#include "Permit.h"
#include "ParkingArea.h"
#include "WaitingListEntry.h"
#include "Violation.h"
#include "Appeal.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

Driver::Driver(int userId,
    std::string name,
    std::string role,
    bool hasDisabilityPriority,
    std::string disabilityProof)
    : User(userId, name, role)
{
    this->hasDisabilityPriority = hasDisabilityPriority;
    this->disabilityProof = disabilityProof;
}

// FR-01: a driver can only use driver functions.
// AT-01A: a Student must NOT be able to review (approve/reject) permits.
bool Driver::hasAccess(std::string function) const
{
    return function == "registerVehicle"
        || function == "updateVehicle"
        || function == "submitPermitApplication"
        || function == "renewPermit"
        || function == "viewParkingAvailability"
        || function == "joinWaitingList"
        || function == "confirmAcceptance"
        || function == "viewNotifications"
        || function == "viewViolations"
        || function == "submitAppeal"
        || function == "viewAppealStatus";
}

// FR-02: the new vehicle belongs to this driver
Vehicle* Driver::registerVehicle(std::string plateNumber,
    std::string make,
    std::string model,
    std::string color)
{
    return new Vehicle(Vehicle::generateId(), plateNumber, make, model, color, getUserId());
}

// FR-02: a driver can only update their own vehicle
bool Driver::updateVehicle(Vehicle* vehicle,
    std::string make,
    std::string model,
    std::string color)
{
    if (vehicle == nullptr || vehicle->getOwnerId() != getUserId())
    {
        return false;
    }
    vehicle->updateDetails(make, model, color);
    return true;
}

// FR-03: a new semester application starts as Pending.
// The semester dates are set by PermitController with Permit::updateDates().
Permit* Driver::submitPermitApplication(Vehicle* vehicle,
    std::string disabilityProof)
{
    if (vehicle == nullptr || vehicle->getOwnerId() != getUserId())
    {
        return nullptr;
    }
    if (!disabilityProof.empty())
    {
        this->disabilityProof = disabilityProof;   // kept for the administrator's review (FR-04)
    }
    return new Permit(Permit::generateId(), "Semester", "", "", vehicle->getVehicleId(), getUserId());
}

// FR-12: the request time is saved; FR-13: the priority level is saved with it
WaitingListEntry* Driver::joinWaitingList(ParkingArea* area)
{
    if (area == nullptr)
    {
        return nullptr;
    }
    return new WaitingListEntry(WaitingListEntry::generateId(), getUserId(), area->getAreaId(),
        DateUtils::now(), getPriorityLevel());
}

// FR-10: only violations linked to this driver's account
std::vector<Violation*> Driver::viewViolations(const std::vector<Violation*>& recordedViolations) const
{
    std::vector<Violation*> mine;
    for (Violation* violation : recordedViolations)
    {
        if (violation->getOwnerId() == getUserId())
        {
            mine.push_back(violation);
        }
    }
    return mine;
}

// FR-10 / NFR-BUS-01 / AT-10B: own violation, within 7 calendar days, with evidence
Appeal* Driver::submitAppeal(Violation* violation, std::string evidence)
{
    if (violation == nullptr || violation->getOwnerId() != getUserId()
        || !violation->isAppealAvailable() || CsvUtils::trim(evidence).empty())
    {
        return nullptr;
    }
    violation->startAppealReview();
    return new Appeal(Appeal::generateId(), violation, getUserId(), evidence);
}

std::string Driver::viewAppealStatus(Appeal* appeal) const
{
    if (appeal == nullptr || appeal->getDriverId() != getUserId())
    {
        return "Access denied";
    }
    if (appeal->getStatus() == "Pending")
    {
        return "Pending (under review)";
    }
    return appeal->getStatus() + " - reason: " + appeal->getDecisionReason();
}

int Driver::getPriorityLevel() const
{
    if (hasDisabilityPriority)
    {
        return 1;
    }
    if (getRole() == "Faculty" || getRole() == "Staff")
    {
        return 2;
    }
    return 3;
}

bool Driver::getHasDisabilityPriority() const
{
    return hasDisabilityPriority;
}

std::string Driver::getDisabilityProof() const
{
    return disabilityProof;
}

void Driver::setHasDisabilityPriority(bool hasDisabilityPriority)
{
    this->hasDisabilityPriority = hasDisabilityPriority;
}

// userId,role,name,hasDisabilityPriority,disabilityProof
std::string Driver::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(getUserId()), getRole(), getName(),
        CsvUtils::fromBool(hasDisabilityPriority), disabilityProof });
}
