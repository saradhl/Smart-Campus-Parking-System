#pragma once
#include <string>
#include <vector>
#include "User.h"

class Vehicle;
class Permit;
class ParkingArea;
class WaitingListEntry;
class Violation;
class Appeal;

// A student, faculty member or staff member who parks on campus.
// The role attribute holds "Student", "Faculty" or "Staff" (used by FR-13 ranking).
// Driver methods create the new objects and check the rules that belong to the driver;
// controllers check the rules that need the stored data (e.g. unique plate) and save the objects.
class Driver : public User {
private:
    bool hasDisabilityPriority;    // true only after the Parking Administrator approves the proof
    std::string disabilityProof;   // [0..1]: empty when no proof was uploaded

public:
    Driver(int userId,
        std::string name,
        std::string role,
        bool hasDisabilityPriority,
        std::string disabilityProof);

    // FR-01: functions a driver may use
    bool hasAccess(std::string function) const override;

    Vehicle* registerVehicle(std::string plateNumber,
        std::string make,
        std::string model,
        std::string color);                                            // FR-02
    bool updateVehicle(Vehicle* vehicle,
        std::string make,
        std::string model,
        std::string color);                                            // FR-02
    Permit* submitPermitApplication(Vehicle* vehicle,
        std::string disabilityProof);                                  // FR-03
    WaitingListEntry* joinWaitingList(ParkingArea* area);              // FR-12, FR-13
    std::vector<Violation*> viewViolations(
        const std::vector<Violation*>& recordedViolations) const;      // FR-08, FR-10
    Appeal* submitAppeal(Violation* violation, std::string evidence);  // FR-10
    std::string viewAppealStatus(Appeal* appeal) const;                // FR-10

    // FR-13: 1 = approved disability priority, 2 = faculty/staff, 3 = student
    int getPriorityLevel() const;

    bool getHasDisabilityPriority() const;
    std::string getDisabilityProof() const;
    void setHasDisabilityPriority(bool hasDisabilityPriority);

    std::string toCSV() const override;
};
