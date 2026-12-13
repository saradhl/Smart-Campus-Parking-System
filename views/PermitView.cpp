#include "PermitView.h"
#include "Input.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/Vehicle.h"
#include "../models/Permit.h"
#include <iostream>

PermitView::PermitView(AppContext* app)
{
    this->app = app;
}

bool PermitView::handle(User* user, std::string function)
{
    Driver* driver = dynamic_cast<Driver*>(user);

    if (function == "registerVehicle")
    {
        registerVehicle(driver);
    }
    else if (function == "updateVehicle")
    {
        updateVehicle(driver);
    }
    else if (function == "submitPermitApplication")
    {
        applyForPermit(driver);
    }
    else if (function == "renewPermit")
    {
        renewPermit(driver);
    }
    else if (function == "approvePermit")
    {
        reviewApplications(user);
    }
    else if (function == "issueVisitorPermit")
    {
        issueVisitorPermit(user);
    }
    else if (function == "checkPermitStatus")
    {
        checkPermitStatus(user);
    }
    else
    {
        return false;
    }
    return true;
}

// UC-01
void PermitView::registerVehicle(Driver* driver)
{
    Input::title("Register a vehicle");
    std::string plate = Input::readLine("Plate number: ");
    std::string make = Input::readLine("Make: ");
    std::string model = Input::readLine("Model: ");
    std::string color = Input::readLine("Color: ");
    Input::showResult(app->vehicles->registerVehicle(driver, plate, make, model, color));
}

void PermitView::updateVehicle(Driver* driver)
{
    Input::title("My vehicles");
    Vehicle* vehicle = chooseVehicle(driver);
    if (vehicle == nullptr)
    {
        return;
    }
    std::cout << "Current: " << vehicle->getMake() << " " << vehicle->getModel() << ", " << vehicle->getColor() << "\n";
    std::string make = Input::readLine("New make: ");
    std::string model = Input::readLine("New model: ");
    std::string color = Input::readLine("New color: ");
    Input::showResult(app->vehicles->updateVehicle(driver, vehicle, make, model, color));
}

// UC-02
void PermitView::applyForPermit(Driver* driver)
{
    Input::title("Apply for a parking permit");
    Vehicle* vehicle = chooseVehicle(driver);
    if (vehicle == nullptr)
    {
        return;
    }
    Semester semester;
    if (!chooseSemester(semester))
    {
        return;
    }
    bool priority = Input::readYesNo("Are you requesting disability priority?");
    std::string proof = "";
    if (priority)
    {
        proof = Input::readLine("Proof file name (e.g. medical_report.pdf): ");
    }
    Input::showResult(app->permits->submitApplication(driver, vehicle, semester, priority, proof));
}

void PermitView::renewPermit(Driver* driver)
{
    Input::title("My permits");
    std::vector<Permit*> permits = app->permits->getPermitsOf(driver);
    if (permits.empty())
    {
        std::cout << "You have no permits yet.\n";
        return;
    }
    for (size_t i = 0; i < permits.size(); i++)
    {
        Permit* permit = permits[i];
        permit->getValidationRequest();   // refresh: past end date -> Expired
        Vehicle* vehicle = app->store->findVehicle(permit->getVehicleId());
        std::cout << (i + 1) << ". Permit #" << permit->getPermitId() << " - "
            << (vehicle != nullptr ? vehicle->getPlateNumber() : "?") << " - " << permit->getStatus()
            << " (" << permit->getStartDate() << " to " << permit->getEndDate() << ")";
        if (permit->getStatus() == "Rejected")
        {
            std::cout << " Reason: " << permit->getRejectionReason();
        }
        std::cout << "\n";
    }
    int choice = Input::readChoice("Choose a permit to renew (0 = back): ", 0, (int)permits.size());
    if (choice == 0)
    {
        return;
    }
    Semester semester;
    if (!chooseSemester(semester))
    {
        return;
    }
    Input::showResult(app->permits->renewPermit(driver, permits[choice - 1], semester));
}

// UC-03
void PermitView::reviewApplications(User* user)
{
    ParkingAdministrator* admin = dynamic_cast<ParkingAdministrator*>(user);
    Input::title("Review permit applications");
    std::vector<Permit*> pending = app->permits->getPendingApplications();
    // UC-03 A3
    if (pending.empty())
    {
        std::cout << "No applications are waiting for review.\n";
        return;
    }
    for (size_t i = 0; i < pending.size(); i++)
    {
        Permit* permit = pending[i];
        Vehicle* vehicle = app->store->findVehicle(permit->getVehicleId());
        Driver* applicant = app->store->findDriver(permit->getApplicantId());
        std::cout << (i + 1) << ". Application #" << permit->getPermitId() << " - "
            << (applicant != nullptr ? applicant->getName() + " (" + applicant->getRole() + ")" : "?") << " - "
            << (vehicle != nullptr ? vehicle->getPlateNumber() : "?") << " - "
            << permit->getStartDate() << " to " << permit->getEndDate()
            << (app->permits->needsProofReview(permit) ? " - disability proof to review" : "") << "\n";
    }
    int choice = Input::readChoice("Choose an application (0 = back): ", 0, (int)pending.size());
    if (choice == 0)
    {
        return;
    }
    Permit* permit = pending[choice - 1];
    Driver* applicant = app->store->findDriver(permit->getApplicantId());

    // UC-03 step 5 / AT-04A: show the proof first
    if (app->permits->needsProofReview(permit))
    {
        std::cout << "Disability-priority proof: " << app->permits->viewDisabilityProof(user, applicant) << "\n";
        bool valid = Input::readYesNo("Is the proof valid?");
        Result proofResult = app->permits->reviewProof(admin, permit, valid);
        Input::showResult(proofResult);
        if (!valid)
        {
            return;
        }
    }

    std::cout << "1. Approve\n2. Reject\n0. Back\n";
    int decision = Input::readChoice("Decision: ", 0, 2);
    if (decision == 1)
    {
        Input::showResult(app->permits->approve(admin, permit));
    }
    else if (decision == 2)
    {
        std::string reason = Input::readLine("Rejection reason: ");
        Input::showResult(app->permits->reject(admin, permit, reason));
    }
}

// UC-04
void PermitView::issueVisitorPermit(User* user)
{
    Input::title("Issue a visitor permit (valid for one day)");
    std::string plate = Input::readLine("Visitor's plate number: ");
    std::string make = Input::readLine("Make: ");
    std::string model = Input::readLine("Model: ");
    std::string color = Input::readLine("Color: ");
    std::string day = Input::readDate("Day of the visit (YYYY-MM-DD): ");
    Input::showResult(app->permits->issueVisitorPermit(dynamic_cast<ParkingAdministrator*>(user),
        plate, make, model, color, day));
}

// FR-06
void PermitView::checkPermitStatus(User* user)
{
    Input::title("Check a vehicle's permit status");
    std::string plate = Input::readLine("Plate number: ");
    std::cout << app->gate->checkPermitStatus(dynamic_cast<SecurityOfficer*>(user), plate) << "\n";
}

Vehicle* PermitView::chooseVehicle(Driver* driver)
{
    std::vector<Vehicle*> vehicles = app->vehicles->getVehiclesOf(driver);
    if (vehicles.empty())
    {
        std::cout << "You have no registered vehicles. Register a vehicle first.\n";
        return nullptr;
    }
    for (size_t i = 0; i < vehicles.size(); i++)
    {
        std::cout << (i + 1) << ". " << vehicles[i]->getPlateNumber() << " - " << vehicles[i]->getMake() << " "
            << vehicles[i]->getModel() << ", " << vehicles[i]->getColor() << "\n";
    }
    int choice = Input::readChoice("Choose a vehicle (0 = back): ", 0, (int)vehicles.size());
    return choice == 0 ? nullptr : vehicles[choice - 1];
}

bool PermitView::chooseSemester(Semester& semester)
{
    std::vector<Semester> semesters = app->permits->getOpenSemesters();
    if (semesters.empty())
    {
        std::cout << "No academic semester is open for applications.\n";
        return false;
    }
    for (size_t i = 0; i < semesters.size(); i++)
    {
        std::cout << (i + 1) << ". " << semesters[i].name << " (" << semesters[i].startDate << " to "
            << semesters[i].endDate << ")\n";
    }
    int choice = Input::readChoice("Choose a semester (0 = back): ", 0, (int)semesters.size());
    if (choice == 0)
    {
        return false;
    }
    semester = semesters[choice - 1];
    return true;
}
