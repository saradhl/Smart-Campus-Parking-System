#include "Permit.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

int Permit::nextId = 1;

Permit::Permit(int permitId,
    std::string permitType,
    std::string startDate,
    std::string endDate,
    int vehicleId,
    int applicantId)
{
    this->permitId = permitId;
    this->permitType = permitType;
    this->startDate = startDate;
    this->endDate = endDate;
    this->status = "Pending";
    this->rejectionReason = "";
    this->vehicleId = vehicleId;
    this->applicantId = applicantId;
    registerId(permitId);
}
// State diagram: only a Pending application can be approved
void Permit::approveApplication()
{
    if (status == "Pending")
    {
        status = "Approved";
        rejectionReason = "";
    }
}

// State diagram: rejectApplication() [reason provided]
// FR-04 / AT-04B: a blank reason is not accepted
void Permit::rejectApplication(std::string reason)
{
    if (status == "Pending" && !CsvUtils::trim(reason).empty())
    {
        status = "Rejected";
        rejectionReason = reason;
    }
}
// FR-06: valid = Approved and today is between the start and end dates.
// Uses the shared DateUtils so it works on every compiler.
bool Permit::getValidationRequest()
{
    std::string currentDate = DateUtils::today();

    if (status == "Approved" && currentDate > endDate)
    {
        revokeGateAccess();
        return false;
    }

    return status == "Approved" &&
        currentDate >= startDate &&
        currentDate <= endDate;
}
void Permit::revokeGateAccess()
{
    if (status == "Approved")
    {
        status = "Expired";
    }
}
void Permit::renewPermit()
{
    if (status == "Expired")
    {
        status = "Pending";
        rejectionReason = "";
    }
}
void Permit::updateDates(std::string newStartDate,
    std::string newEndDate)
{
    if (status == "Pending" && newStartDate <= newEndDate)
    {
        startDate = newStartDate;
        endDate = newEndDate;
    }
}

int Permit::getPermitId() const
{
    return permitId;
}

std::string Permit::getPermitType() const
{
    return permitType;
}

std::string Permit::getStatus() const
{
    return status;
}

std::string Permit::getStartDate() const
{
    return startDate;
}

std::string Permit::getEndDate() const
{
    return endDate;
}

std::string Permit::getRejectionReason() const
{
    return rejectionReason;
}

int Permit::getVehicleId() const
{
    return vehicleId;
}

int Permit::getApplicantId() const
{
    return applicantId;
}

// permitId,permitType,status,startDate,endDate,rejectionReason,vehicleId,applicantId
std::string Permit::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(permitId), permitType, status, startDate, endDate,
        rejectionReason, CsvUtils::fromInt(vehicleId), CsvUtils::fromInt(applicantId) });
}

Permit* Permit::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 8)
    {
        return nullptr;
    }
    Permit* permit = new Permit(CsvUtils::toInt(fields[0]), fields[1], fields[3], fields[4],
        CsvUtils::toInt(fields[6]), CsvUtils::toInt(fields[7]));
    permit->status = fields[2];
    permit->rejectionReason = fields[5];
    return permit;
}

int Permit::generateId()
{
    return nextId++;
}

void Permit::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
