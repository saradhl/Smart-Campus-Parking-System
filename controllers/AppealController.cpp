#include "AppealController.h"
#include "../models/Driver.h"
#include "../models/AppealOfficer.h"
#include "../models/Violation.h"
#include "../models/Appeal.h"
#include "../utils/CsvUtils.h"

AppealController::AppealController(DataStore* store, NotificationController* notifications)
{
    this->store = store;
    this->notifications = notifications;
}

Result AppealController::submitAppeal(Driver* driver, Violation* violation, std::string evidence)
{
    if (driver == nullptr || !driver->hasAccess("submitAppeal"))
    {
        return Result::fail("Access denied.");
    }
    // AT-10B: only violations linked to your own account
    if (violation == nullptr || violation->getOwnerId() != driver->getUserId())
    {
        return Result::fail("You can only appeal a violation linked to your account.");
    }
    if (store->findAppealForViolation(violation->getViolationId()) != nullptr)
    {
        return Result::fail("This violation already has an appeal.");
    }
    // NFR-BUS-01 / AT-10B
    if (!violation->isAppealAvailable())
    {
        return Result::fail("The appeal window is closed (appeals must be submitted within 7 calendar days).");
    }
    if (CsvUtils::trim(evidence).empty())
    {
        return Result::fail("Please add supporting evidence (file name or description).");
    }

    Appeal* appeal = driver->submitAppeal(violation, CsvUtils::trim(evidence));
    store->getAppeals().push_back(appeal);
    // Violation and Appeal sequence: the Appeals Officer is told there is an appeal to review
    notifications->notifyRole("AppealOfficer", "Appeal", "New appeal #" + std::to_string(appeal->getAppealId())
        + " for violation #" + std::to_string(violation->getViolationId()) + " is waiting for review.");
    return Result::ok("Appeal #" + std::to_string(appeal->getAppealId()) + " submitted. Status: Pending.");
}

std::vector<Appeal*> AppealController::getAppealsOf(Driver* driver) const
{
    std::vector<Appeal*> result;
    if (driver == nullptr)
    {
        return result;
    }
    for (Appeal* appeal : store->getAppeals())
    {
        if (appeal->getDriverId() == driver->getUserId())
        {
            result.push_back(appeal);
        }
    }
    return result;
}

std::vector<Appeal*> AppealController::getPendingAppeals() const
{
    std::vector<Appeal*> pending;
    for (Appeal* appeal : store->getAppeals())
    {
        if (appeal->getStatus() == "Pending")
        {
            pending.push_back(appeal);
        }
    }
    return pending;
}

Result AppealController::decide(AppealOfficer* officer, Appeal* appeal, bool acceptAppeal, std::string reason)
{
    if (officer == nullptr || !officer->hasAccess(acceptAppeal ? "acceptAppeal" : "rejectAppeal"))
    {
        return Result::fail("Access denied.");
    }
    if (appeal == nullptr || appeal->getStatus() != "Pending")
    {
        return Result::fail("Only a pending appeal can be decided.");
    }
    // AT-11A: a decision needs a reason
    if (CsvUtils::trim(reason).empty())
    {
        return Result::fail("A decision reason is required.");
    }

    if (acceptAppeal)
    {
        officer->acceptAppeal(appeal, reason);
    }
    else
    {
        officer->rejectAppeal(appeal, reason);
    }

    // FR-15: the driver is told about the decision
    std::string fineText = acceptAppeal ? "The fine was cancelled." : "The fine stays active.";
    notifications->notify(appeal->getDriverId(), "Appeal", "Your appeal #" + std::to_string(appeal->getAppealId())
        + " was " + appeal->getStatus() + ". Reason: " + appeal->getDecisionReason() + ". " + fineText);
    return Result::ok("Appeal #" + std::to_string(appeal->getAppealId()) + " " + appeal->getStatus() + ". " + fineText);
}

void AppealController::sendOverdueReminders()
{
    for (Appeal* appeal : store->getAppeals())
    {
        if (appeal->isOverdue() && !appeal->isReminderSent())
        {
            notifications->notifyRole("AppealOfficer", "Reminder", "Reminder: appeal #"
                + std::to_string(appeal->getAppealId()) + " (submitted " + appeal->getSubmissionDate()
                + ") has not been decided within 5 working days.");
            appeal->markReminderSent();
        }
    }
}
