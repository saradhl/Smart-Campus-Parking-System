#include "ViolationView.h"
#include "Input.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/AppealOfficer.h"
#include "../models/ViolationType.h"
#include "../models/Violation.h"
#include "../models/Appeal.h"
#include "../utils/CsvUtils.h"
#include <iostream>
#include <vector>

ViolationView::ViolationView(AppContext* app)
{
    this->app = app;
}

bool ViolationView::handle(User* user, std::string function)
{
    Driver* driver = dynamic_cast<Driver*>(user);

    if (function == "createViolationType")
    {
        createType(user);
    }
    else if (function == "updateViolationType")
    {
        updateType(user);
    }
    else if (function == "recordViolation")
    {
        recordViolation(user);
    }
    else if (function == "viewViolations")
    {
        myViolations(driver);
    }
    else if (function == "submitAppeal")
    {
        submitAppeal(driver);
    }
    else if (function == "viewAppealStatus")
    {
        myAppeals(driver);
    }
    else if (function == "acceptAppeal")
    {
        reviewAppeals(user);
    }
    else
    {
        return false;
    }
    return true;
}

ViolationType* ViolationView::chooseType()
{
    std::vector<ViolationType*> types = app->violations->getTypes();
    if (types.empty())
    {
        std::cout << "No violation types are configured yet.\n";
        return nullptr;
    }
    for (size_t i = 0; i < types.size(); i++)
    {
        std::cout << (i + 1) << ". " << types[i]->getName() << " - " << CsvUtils::fromDouble(types[i]->getAmount())
            << " EGP\n";
    }
    int choice = Input::readChoice("Choose a violation type (0 = back): ", 0, (int)types.size());
    return choice == 0 ? nullptr : types[choice - 1];
}

// FR-09
void ViolationView::createType(User* user)
{
    Input::title("Add a violation type");
    std::string name = Input::readLine("Name: ");
    std::string description = Input::readLine("Description: ");
    double amount = Input::readPositiveNumber("Fine amount (EGP): ");
    Input::showResult(app->violations->createType(dynamic_cast<ParkingAdministrator*>(user), name, description, amount));
}

// FR-09 / AT-09A
void ViolationView::updateType(User* user)
{
    Input::title("Change a fine amount");
    ViolationType* type = chooseType();
    if (type == nullptr)
    {
        return;
    }
    double amount = Input::readPositiveNumber("New fine amount (EGP): ");
    Input::showResult(app->violations->updateType(dynamic_cast<ParkingAdministrator*>(user), type, amount));
}

// FR-07 / FR-08
void ViolationView::recordViolation(User* user)
{
    Input::title("Record a violation");
    std::string plate = Input::readLine("Plate number: ");
    ViolationType* type = chooseType();
    if (type == nullptr)
    {
        return;
    }
    std::string dateTime = Input::readDateTimeOrEmpty("Date and time (YYYY-MM-DD HH:MM:SS, Enter = now): ");
    Input::showResult(app->violations->recordViolation(dynamic_cast<SecurityOfficer*>(user), plate, type, dateTime));
}

void ViolationView::myViolations(Driver* driver)
{
    Input::title("My violations");
    std::vector<Violation*> violations = app->violations->getViolationsOf(driver);
    if (violations.empty())
    {
        std::cout << "You have no violations.\n";
        return;
    }
    for (Violation* violation : violations)
    {
        std::cout << "#" << violation->getViolationId() << " - " << violation->getPlateNumber() << " - "
            << (violation->getType() != nullptr ? violation->getType()->getName() : "?") << " - "
            << violation->getDateTime() << " - Fine: " << CsvUtils::fromDouble(violation->getFineAmount()) << " EGP"
            << (violation->isFineActive() ? "" : " (cancelled)") << " - " << violation->getStatus()
            << (violation->isAppealAvailable() ? " - can be appealed" : "") << "\n";
    }
    std::cout << "(This system does not process payments.)\n";
}

// FR-10
void ViolationView::submitAppeal(Driver* driver)
{
    Input::title("Appeal a violation");
    std::vector<Violation*> violations = app->violations->getViolationsOf(driver);
    if (violations.empty())
    {
        std::cout << "You have no violations.\n";
        return;
    }
    for (size_t i = 0; i < violations.size(); i++)
    {
        std::cout << (i + 1) << ". Violation #" << violations[i]->getViolationId() << " - "
            << violations[i]->getDateTime() << " - " << violations[i]->getStatus()
            << (violations[i]->isAppealAvailable() ? " - can be appealed" : "") << "\n";
    }
    int choice = Input::readChoice("Choose a violation (0 = back): ", 0, (int)violations.size());
    if (choice == 0)
    {
        return;
    }
    std::string evidence = Input::readLine("Evidence (file name or short description): ");
    Input::showResult(app->appeals->submitAppeal(driver, violations[choice - 1], evidence));
}

void ViolationView::myAppeals(Driver* driver)
{
    Input::title("My appeals");
    std::vector<Appeal*> appeals = app->appeals->getAppealsOf(driver);
    if (appeals.empty())
    {
        std::cout << "You have no appeals.\n";
        return;
    }
    for (Appeal* appeal : appeals)
    {
        std::cout << "Appeal #" << appeal->getAppealId() << " for violation #" << appeal->getViolationId()
            << " (submitted " << appeal->getSubmissionDate() << "): " << driver->viewAppealStatus(appeal) << "\n";
    }
}

// FR-11
void ViolationView::reviewAppeals(User* user)
{
    Input::title("Review appeals");
    std::vector<Appeal*> pending = app->appeals->getPendingAppeals();
    if (pending.empty())
    {
        std::cout << "No appeals are waiting for review.\n";
        return;
    }
    for (size_t i = 0; i < pending.size(); i++)
    {
        Appeal* appeal = pending[i];
        Violation* violation = appeal->getViolation();
        std::cout << (i + 1) << ". Appeal #" << appeal->getAppealId() << " - submitted " << appeal->getSubmissionDate();
        if (violation != nullptr)
        {
            std::cout << " - violation #" << violation->getViolationId() << " (" << violation->getPlateNumber()
                << ", " << violation->getDateTime() << ", " << CsvUtils::fromDouble(violation->getFineAmount()) << " EGP)";
        }
        std::cout << (appeal->isOverdue() ? " - OVERDUE" : "") << "\n     Evidence: " << appeal->getEvidence() << "\n";
    }
    int choice = Input::readChoice("Choose an appeal (0 = back): ", 0, (int)pending.size());
    if (choice == 0)
    {
        return;
    }
    std::cout << "1. Accept (cancel the fine)\n2. Reject (keep the fine)\n0. Back\n";
    int decision = Input::readChoice("Decision: ", 0, 2);
    if (decision == 0)
    {
        return;
    }
    std::string reason = Input::readLine("Reason: ");
    Input::showResult(app->appeals->decide(dynamic_cast<AppealOfficer*>(user), pending[choice - 1], decision == 1, reason));
}
