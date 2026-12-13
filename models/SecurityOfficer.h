#pragma once
#include <string>
#include "User.h"

class Vehicle;
class ViolationType;
class Violation;

class SecurityOfficer : public User {
private:
    std::string badgeNumber;

public:
    SecurityOfficer(int userId,
        std::string name,
        std::string badgeNumber);

    // FR-01: functions a security officer may use
    bool hasAccess(std::string function) const override;

    // FR-06: the officer sees the same permit status the gate uses.
    // GateController finds the vehicle by plate (nullptr = not registered).
    std::string checkPermitStatus(Vehicle* vehicle);
    // FR-07 / FR-08: plate, type, date and time; the fine is calculated from the type
    Violation* recordViolation(std::string plateNumber,
        ViolationType* type,
        std::string dateTime);

    std::string getBadgeNumber() const;
    std::string toCSV() const override;
};
