#pragma once
#include <string>
#include "User.h"

class Permit;
class Vehicle;
class ViolationType;

class ParkingAdministrator : public User {
private:
    std::string employeeNumber;

public:
    ParkingAdministrator(int userId,
        std::string name,
        std::string employeeNumber);

    // FR-01: functions a parking administrator may use
    bool hasAccess(std::string function) const override;

    void approvePermit(Permit* permit);                               // FR-04
    void rejectPermit(Permit* permit, std::string reason);            // FR-04
    void reviewDisabilityProof(Permit* permit, bool approved);        // FR-04
    Permit* issueVisitorPermit(Vehicle* visitorVehicle,
        std::string day);                                             // FR-03 (one day)
    ViolationType* createViolationType(std::string name,
        std::string description,
        double amount);                                               // FR-09
    void updateViolationType(ViolationType* type, double amount);     // FR-09

    std::string getEmployeeNumber() const;
    std::string toCSV() const override;
};
