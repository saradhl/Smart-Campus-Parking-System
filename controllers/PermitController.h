#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"
#include "../utils/Result.h"
#include "NotificationController.h"

class User;
class Driver;
class ParkingAdministrator;
class Vehicle;
class Permit;

// FR-03: a permit is valid for one academic semester
struct Semester {
    std::string name;
    std::string startDate;
    std::string endDate;
};

// FR-03 / FR-04 / NFR-SEC-01: permit applications, renewals, reviews and visitor permits
// (UC-02, UC-03, UC-04)
class PermitController {
private:
    DataStore* store;
    NotificationController* notifications;
    std::vector<Semester> semesters;

    bool hasOverlappingPermit(Vehicle* vehicle, Permit* ignore, std::string startDate, std::string endDate) const;
    void notifyDecision(Permit* permit);

public:
    PermitController(DataStore* store, NotificationController* notifications);

    // Semesters a driver can still apply for (end date not passed)
    std::vector<Semester> getOpenSemesters() const;

    // UC-02 / AT-03A
    Result submitApplication(Driver* driver, Vehicle* vehicle, Semester semester,
        bool requestsDisabilityPriority, std::string disabilityProof);
    // FR-03 / AT-03A: an expired permit can be renewed for a new semester
    Result renewPermit(Driver* driver, Permit* permit, Semester semester);

    // UC-03 / AT-04A / AT-04B
    std::vector<Permit*> getPendingApplications() const;
    bool needsProofReview(Permit* permit) const;
    Result reviewProof(ParkingAdministrator* admin, Permit* permit, bool proofIsValid);
    Result approve(ParkingAdministrator* admin, Permit* permit);
    Result reject(ParkingAdministrator* admin, Permit* permit, std::string reason);

    // UC-04 / AT-03B
    Result issueVisitorPermit(ParkingAdministrator* admin, std::string plateNumber, std::string make,
        std::string model, std::string color, std::string day);

    // NFR-SEC-01: only the owner and the Parking Administrator can see the proof
    std::string viewDisabilityProof(User* viewer, Driver* owner) const;

    std::vector<Permit*> getPermitsOf(Driver* driver) const;
    // Approved permits whose end date has passed become Expired
    void expireOldPermits();
};
