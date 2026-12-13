#include "Appeal.h"
#include "Violation.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

int Appeal::nextId = 1;

Appeal::Appeal(int appealId,
    Violation* violation,
    int driverId,
    std::string evidence)
{
    this->appealId = appealId;
    this->violation = violation;
    this->violationId = (violation != nullptr) ? violation->getViolationId() : 0;
    this->driverId = driverId;
    this->evidence = evidence;
    this->submissionDate = DateUtils::today();
    this->status = "Pending";
    this->decisionReason = "";
    this->reminderSent = false;
    registerId(appealId);
}

// Sequence diagram: accept(reason) -> saveReason(reason) -> Violation.cancelFine()
void Appeal::accept(std::string reason)
{
    if (status != "Pending" || CsvUtils::trim(reason).empty())
    {
        return;
    }
    status = "Accepted";
    saveReason(reason);
    if (violation != nullptr)
    {
        violation->cancelFine();
    }
}

// Sequence diagram: reject(reason) -> saveReason(reason) -> Violation.keepFineActive()
void Appeal::reject(std::string reason)
{
    if (status != "Pending" || CsvUtils::trim(reason).empty())
    {
        return;
    }
    status = "Rejected";
    saveReason(reason);
    if (violation != nullptr)
    {
        violation->keepFineActive();
    }
}

bool Appeal::isOverdue() const
{
    return status == "Pending"
        && DateUtils::workingDaysBetween(submissionDate, DateUtils::today()) >= 5;
}

void Appeal::saveReason(std::string reason)
{
    decisionReason = reason;
}

void Appeal::markReminderSent()
{
    reminderSent = true;
}

bool Appeal::isReminderSent() const
{
    return reminderSent;
}

int Appeal::getAppealId() const
{
    return appealId;
}

std::string Appeal::getSubmissionDate() const
{
    return submissionDate;
}

std::string Appeal::getEvidence() const
{
    return evidence;
}

std::string Appeal::getStatus() const
{
    return status;
}

std::string Appeal::getDecisionReason() const
{
    return decisionReason;
}

Violation* Appeal::getViolation() const
{
    return violation;
}

int Appeal::getViolationId() const
{
    return violationId;
}

int Appeal::getDriverId() const
{
    return driverId;
}

void Appeal::setViolation(Violation* violation)
{
    this->violation = violation;
}

// appealId,submissionDate,evidence,status,decisionReason,violationId,driverId,reminderSent
std::string Appeal::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(appealId), submissionDate, evidence, status,
        decisionReason, CsvUtils::fromInt(violationId), CsvUtils::fromInt(driverId),
        CsvUtils::fromBool(reminderSent) });
}

Appeal* Appeal::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 8)
    {
        return nullptr;
    }
    Appeal* appeal = new Appeal(CsvUtils::toInt(fields[0]), nullptr, CsvUtils::toInt(fields[6]), fields[2]);
    appeal->submissionDate = fields[1];
    appeal->status = fields[3];
    appeal->decisionReason = fields[4];
    appeal->violationId = CsvUtils::toInt(fields[5]);
    appeal->reminderSent = CsvUtils::toBool(fields[7]);
    return appeal;
}

int Appeal::generateId()
{
    return nextId++;
}

void Appeal::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
