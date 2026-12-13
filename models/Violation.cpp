#include "Violation.h"
#include "ViolationType.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

int Violation::nextId = 1;

Violation::Violation(int violationId,
    std::string plateNumber,
    std::string dateTime,
    ViolationType* type)
{
    this->violationId = violationId;
    this->plateNumber = plateNumber;
    this->dateTime = dateTime;
    this->type = type;
    this->typeId = (type != nullptr) ? type->getTypeId() : 0;
    this->fineAmount = 0;
    this->status = "Registered";
    this->vehicleId = 0;
    this->ownerId = 0;
    registerId(violationId);
}

double Violation::calculateFine()
{
    if (type != nullptr)
    {
        fineAmount = type->getAmount();
    }
    return fineAmount;
}

void Violation::cancelFine()
{
    if (status == "Appeal review")
    {
        status = "Appeal accepted";
    }
}

// NFR-BUS-01: "within 7 calendar days of the violation date"
// e.g. violation on the 1st -> appeal allowed until the 8th
bool Violation::isAppealAvailable() const
{
    if (status != "Registered")
    {
        return false;
    }
    int days = DateUtils::daysBetween(getDate(), DateUtils::today());
    return days >= 0 && days <= 7;
}

void Violation::markUnregisteredVehicle()
{
    status = "Unregistered";
    vehicleId = 0;
    ownerId = 0;
}

void Violation::appealWindowExpires()
{
    if (status == "Registered" && DateUtils::daysBetween(getDate(), DateUtils::today()) > 7)
    {
        status = "Appeal window closed";
    }
}

void Violation::keepFineActive()
{
    if (status == "Appeal review")
    {
        status = "Appeal rejected";
    }
}

void Violation::linkToVehicle(int vehicleId, int ownerId)
{
    this->vehicleId = vehicleId;
    this->ownerId = ownerId;
    this->status = "Registered";
}

void Violation::startAppealReview()
{
    if (status == "Registered")
    {
        status = "Appeal review";
    }
}

bool Violation::isFineActive() const
{
    return status != "Appeal accepted";
}

int Violation::getViolationId() const
{
    return violationId;
}

std::string Violation::getPlateNumber() const
{
    return plateNumber;
}

std::string Violation::getDateTime() const
{
    return dateTime;
}

std::string Violation::getDate() const
{
    return dateTime.substr(0, 10);
}

double Violation::getFineAmount() const
{
    return fineAmount;
}

std::string Violation::getStatus() const
{
    return status;
}

ViolationType* Violation::getType() const
{
    return type;
}

int Violation::getTypeId() const
{
    return typeId;
}

int Violation::getVehicleId() const
{
    return vehicleId;
}

int Violation::getOwnerId() const
{
    return ownerId;
}

void Violation::setType(ViolationType* type)
{
    this->type = type;
}

// violationId,plateNumber,dateTime,fineAmount,status,typeId,vehicleId,ownerId
std::string Violation::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(violationId), plateNumber, dateTime,
        CsvUtils::fromDouble(fineAmount), status, CsvUtils::fromInt(typeId),
        CsvUtils::fromInt(vehicleId), CsvUtils::fromInt(ownerId) });
}

Violation* Violation::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 8)
    {
        return nullptr;
    }
    Violation* violation = new Violation(CsvUtils::toInt(fields[0]), fields[1], fields[2], nullptr);
    violation->fineAmount = CsvUtils::toDouble(fields[3]);
    violation->status = fields[4];
    violation->typeId = CsvUtils::toInt(fields[5]);
    violation->vehicleId = CsvUtils::toInt(fields[6]);
    violation->ownerId = CsvUtils::toInt(fields[7]);
    return violation;
}

int Violation::generateId()
{
    return nextId++;
}

void Violation::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
