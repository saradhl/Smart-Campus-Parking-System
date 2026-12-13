#pragma once
#include <string>
#include "User.h"

class ITAdministrator : public User {
private:
    std::string employeeNumber;

public:
    ITAdministrator(int userId,
        std::string name,
        std::string employeeNumber);

    // FR-01: functions an IT administrator may use
    bool hasAccess(std::string function) const override;

    // FR-01: the IT Administrator assigns each user a system role
    void assignRole(User* user, std::string role);

    std::string getEmployeeNumber() const;
    std::string toCSV() const override;
};
