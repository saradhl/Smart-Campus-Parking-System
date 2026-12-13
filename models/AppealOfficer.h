#pragma once
#include <string>
#include "User.h"

class Appeal;

class AppealOfficer : public User {
private:
    std::string employeeNumber;

public:
    AppealOfficer(int userId,
        std::string name,
        std::string employeeNumber);

    // FR-01: functions an appeal officer may use
    bool hasAccess(std::string function) const override;

    void acceptAppeal(Appeal* appeal, std::string reason);   // FR-11: cancels the fine
    void rejectAppeal(Appeal* appeal, std::string reason);   // FR-11: fine stays active

    std::string getEmployeeNumber() const;
    std::string toCSV() const override;
};
