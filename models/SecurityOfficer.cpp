#include "SecurityOfficer.h"
#include "Vehicle.h"
#include "Permit.h"
#include "Violation.h"
#include "ViolationType.h"
#include "../utils/CsvUtils.h"

SecurityOfficer::SecurityOfficer(int userId,
    std::string name,
    std::string badgeNumber)
    : User(userId, name, "SecurityOfficer")
{
    this->badgeNumber = badgeNumber;
}

// FR-01: functions a security officer may use
bool SecurityOfficer::hasAccess(std::string function) const
{
    return function == "checkPermitStatus"
        || function == "recordViolation";
}

std::string SecurityOfficer::checkPermitStatus(Vehicle* vehicle)
{
    if (vehicle == nullptr)
    {
        return "NOT VALID - vehicle is not registered";
    }

    Permit* active = vehicle->getActivePermit();
    if (active != nullptr)
    {
        return "VALID - " + active->getPermitType() + " permit #" + std::to_string(active->getPermitId())
            + ", Approved, " + active->getStartDate() + " to " + active->getEndDate();
    }

    std::vector<Permit*> permits = vehicle->getPermits();
    if (permits.empty())
    {
        return "NOT VALID - no permit for this vehicle";
    }
    Permit* latest = permits.back();
    return "NOT VALID - latest permit #" + std::to_string(latest->getPermitId()) + " is "
        + latest->getStatus() + " (" + latest->getStartDate() + " to " + latest->getEndDate() + ")";
}

Violation* SecurityOfficer::recordViolation(std::string plateNumber,
    ViolationType* type,
    std::string dateTime)
{
    if (type == nullptr || plateNumber.empty())
    {
        return nullptr;
    }
    Violation* violation = new Violation(Violation::generateId(), plateNumber, dateTime, type);
    violation->calculateFine();
    return violation;
}

std::string SecurityOfficer::getBadgeNumber() const
{
    return badgeNumber;
}

// userId,role,name,badgeNumber
std::string SecurityOfficer::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(getUserId()), getRole(), getName(), badgeNumber });
}
