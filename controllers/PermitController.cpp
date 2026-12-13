#include "PermitController.h"
#include "VehicleController.h"
#include "../models/User.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/Vehicle.h"
#include "../models/Permit.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

PermitController::PermitController(DataStore* store, NotificationController* notifications)
{
    this->store = store;
    this->notifications = notifications;

    // Team policy (Phase 1, Constraint 2): permits are valid for one academic semester
    semesters = {
        { "Fall 2026",   "2026-09-01", "2027-01-31" },
        { "Spring 2027", "2027-02-01", "2027-06-30" },
        { "Summer 2027", "2027-07-01", "2027-08-31" },
        { "Fall 2027",   "2027-09-01", "2028-01-31" }
    };
}

std::vector<Semester> PermitController::getOpenSemesters() const
{
    std::vector<Semester> open;
    for (const Semester& semester : semesters)
    {
        if (semester.endDate >= DateUtils::today())
        {
            open.push_back(semester);
        }
    }
    return open;
}

Result PermitController::submitApplication(Driver* driver, Vehicle* vehicle, Semester semester,
    bool requestsDisabilityPriority, std::string disabilityProof)
{
    if (driver == nullptr || !driver->hasAccess("submitPermitApplication"))
    {
        return Result::fail("Access denied.");
    }
    // UC-02 A1
    if (vehicle == nullptr || vehicle->getOwnerId() != driver->getUserId())
    {
        return Result::fail("Choose one of your registered vehicles first.");
    }
    // UC-02 A3 / AT-03A
    disabilityProof = CsvUtils::trim(disabilityProof);
    if (requestsDisabilityPriority && disabilityProof.empty())
    {
        return Result::fail("A disability-priority application needs supporting proof. Upload the proof and submit again.");
    }
    if (!requestsDisabilityPriority)
    {
        disabilityProof = "";
    }
    if (hasOverlappingPermit(vehicle, nullptr, semester.startDate, semester.endDate))
    {
        return Result::fail("Vehicle " + vehicle->getPlateNumber() + " already has a pending or approved permit for "
            + semester.name + ".");
    }

    Permit* permit = driver->submitPermitApplication(vehicle, disabilityProof);
    permit->updateDates(semester.startDate, semester.endDate);
    vehicle->addPermit(permit);
    store->getPermits().push_back(permit);
    return Result::ok("Application #" + std::to_string(permit->getPermitId()) + " submitted for "
        + semester.name + ". Status: Pending.");
}

Result PermitController::renewPermit(Driver* driver, Permit* permit, Semester semester)
{
    if (driver == nullptr || permit == nullptr || permit->getApplicantId() != driver->getUserId())
    {
        return Result::fail("Choose one of your permits.");
    }
    permit->getValidationRequest();   // an Approved permit past its end date becomes Expired
    if (permit->getStatus() != "Expired")
    {
        return Result::fail("Only an expired permit can be renewed. This permit is " + permit->getStatus() + ".");
    }
    Vehicle* vehicle = store->findVehicle(permit->getVehicleId());
    if (vehicle != nullptr && hasOverlappingPermit(vehicle, permit, semester.startDate, semester.endDate))
    {
        return Result::fail("This vehicle already has a pending or approved permit for " + semester.name + ".");
    }

    // Parking Permit state diagram: Expired -> renewPermit() -> Pending review
    permit->renewPermit();
    permit->updateDates(semester.startDate, semester.endDate);
    return Result::ok("Permit #" + std::to_string(permit->getPermitId()) + " renewed for " + semester.name
        + ". Status: Pending (waiting for review).");
}

std::vector<Permit*> PermitController::getPendingApplications() const
{
    std::vector<Permit*> pending;
    for (Permit* permit : store->getPermits())
    {
        if (permit->getStatus() == "Pending")
        {
            pending.push_back(permit);
        }
    }
    return pending;
}

bool PermitController::needsProofReview(Permit* permit) const
{
    if (permit == nullptr || permit->getStatus() != "Pending")
    {
        return false;
    }
    Driver* applicant = store->findDriver(permit->getApplicantId());
    return applicant != nullptr && !applicant->getDisabilityProof().empty()
        && !applicant->getHasDisabilityPriority();
}

Result PermitController::reviewProof(ParkingAdministrator* admin, Permit* permit, bool proofIsValid)
{
    if (admin == nullptr || !admin->hasAccess("reviewDisabilityProof"))
    {
        return Result::fail("Access denied.");
    }
    if (!needsProofReview(permit))
    {
        return Result::fail("This application has no disability proof waiting for review.");
    }

    Driver* applicant = store->findDriver(permit->getApplicantId());
    if (proofIsValid)
    {
        applicant->setHasDisabilityPriority(true);   // FR-13: now counts as approved disability priority
        admin->reviewDisabilityProof(permit, true);
        return Result::ok("Proof accepted. " + applicant->getName()
            + " now has disability priority. You can approve the application.");
    }

    // UC-03 A2: invalid proof -> application rejected with a reason
    admin->reviewDisabilityProof(permit, false);
    notifyDecision(permit);
    return Result::ok("Proof rejected, so application #" + std::to_string(permit->getPermitId()) + " was rejected.");
}

Result PermitController::approve(ParkingAdministrator* admin, Permit* permit)
{
    if (admin == nullptr || !admin->hasAccess("approvePermit"))
    {
        return Result::fail("Access denied.");
    }
    if (permit == nullptr || permit->getStatus() != "Pending")
    {
        return Result::fail("Only a pending application can be approved.");
    }
    if (needsProofReview(permit))
    {
        return Result::fail("Review the disability-priority proof first.");
    }

    admin->approvePermit(permit);
    notifyDecision(permit);
    return Result::ok("Application #" + std::to_string(permit->getPermitId()) + " approved.");
}

Result PermitController::reject(ParkingAdministrator* admin, Permit* permit, std::string reason)
{
    if (admin == nullptr || !admin->hasAccess("rejectPermit"))
    {
        return Result::fail("Access denied.");
    }
    if (permit == nullptr || permit->getStatus() != "Pending")
    {
        return Result::fail("Only a pending application can be rejected.");
    }
    // AT-04B
    if (CsvUtils::trim(reason).empty())
    {
        return Result::fail("A rejection reason is required.");
    }

    admin->rejectPermit(permit, reason);
    notifyDecision(permit);
    return Result::ok("Application #" + std::to_string(permit->getPermitId()) + " rejected.");
}

Result PermitController::issueVisitorPermit(ParkingAdministrator* admin, std::string plateNumber, std::string make,
    std::string model, std::string color, std::string day)
{
    if (admin == nullptr || !admin->hasAccess("issueVisitorPermit"))
    {
        return Result::fail("Access denied.");
    }
    plateNumber = VehicleController::normalizePlate(plateNumber);
    make = CsvUtils::trim(make);
    model = CsvUtils::trim(model);
    color = CsvUtils::trim(color);
    // UC-04 A1 / A2
    if (plateNumber.empty() || make.empty() || model.empty() || color.empty())
    {
        return Result::fail("Plate number, make, model and color are all required.");
    }
    if (!VehicleController::isValidPlate(plateNumber))
    {
        return Result::fail("The plate number is not valid. Use 3 to 15 letters and digits, e.g. ABC-123.");
    }
    if (!DateUtils::isValidDate(day) || day < DateUtils::today())
    {
        return Result::fail("Choose today or a future day (YYYY-MM-DD).");
    }

    Vehicle* vehicle = store->findVehicleByPlate(plateNumber);
    if (vehicle != nullptr && vehicle->getOwnerId() != 0)
    {
        return Result::fail("This plate belongs to a registered user's vehicle. The owner should apply for a permit.");
    }
    if (vehicle == nullptr)
    {
        vehicle = new Vehicle(Vehicle::generateId(), plateNumber, make, model, color, 0);
        store->getVehicles().push_back(vehicle);
    }
    if (hasOverlappingPermit(vehicle, nullptr, day, day))
    {
        return Result::fail("This vehicle already has a visitor permit for " + day + ".");
    }

    Permit* permit = admin->issueVisitorPermit(vehicle, day);
    vehicle->addPermit(permit);
    store->getPermits().push_back(permit);
    return Result::ok("Visitor permit #" + std::to_string(permit->getPermitId()) + " issued for "
        + plateNumber + ", valid on " + day + " only.");
}

std::string PermitController::viewDisabilityProof(User* viewer, Driver* owner) const
{
    if (viewer == nullptr || owner == nullptr)
    {
        return "Access denied";
    }
    if (viewer->getUserId() != owner->getUserId() && !viewer->hasAccess("reviewDisabilityProof"))
    {
        return "Access denied";
    }
    if (owner->getDisabilityProof().empty())
    {
        return "(no proof uploaded)";
    }
    return owner->getDisabilityProof();
}

std::vector<Permit*> PermitController::getPermitsOf(Driver* driver) const
{
    std::vector<Permit*> result;
    if (driver == nullptr)
    {
        return result;
    }
    for (Permit* permit : store->getPermits())
    {
        if (permit->getApplicantId() == driver->getUserId())
        {
            result.push_back(permit);
        }
    }
    return result;
}

void PermitController::expireOldPermits()
{
    for (Permit* permit : store->getPermits())
    {
        if (permit->getStatus() == "Approved")
        {
            permit->getValidationRequest();
        }
    }
}

bool PermitController::hasOverlappingPermit(Vehicle* vehicle, Permit* ignore, std::string startDate,
    std::string endDate) const
{
    for (Permit* permit : vehicle->getPermits())
    {
        bool active = permit->getStatus() == "Pending" || permit->getStatus() == "Approved";
        bool overlaps = permit->getStartDate() <= endDate && startDate <= permit->getEndDate();
        if (permit != ignore && active && overlaps)
        {
            return true;
        }
    }
    return false;
}

// FR-15: the applicant is told about the decision in the app
void PermitController::notifyDecision(Permit* permit)
{
    if (permit->getApplicantId() == 0)
    {
        return;   // visitor permits have no account to notify
    }
    Vehicle* vehicle = store->findVehicle(permit->getVehicleId());
    std::string plate = (vehicle != nullptr) ? vehicle->getPlateNumber() : "your vehicle";
    std::string text = "Your permit application #" + std::to_string(permit->getPermitId()) + " for " + plate
        + " was " + permit->getStatus();
    if (permit->getStatus() == "Rejected")
    {
        text += ". Reason: " + permit->getRejectionReason();
    }
    else
    {
        text += " (" + permit->getStartDate() + " to " + permit->getEndDate() + ")";
    }
    notifications->notify(permit->getApplicantId(), "Permit", text + ".");
}
