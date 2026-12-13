#include "ITAdministrator.h"
#include "../utils/CsvUtils.h"

ITAdministrator::ITAdministrator(int userId,
    std::string name,
    std::string employeeNumber)
    : User(userId, name, "ITAdministrator")
{
    this->employeeNumber = employeeNumber;
}

// FR-01: functions an IT administrator may use
bool ITAdministrator::hasAccess(std::string function) const
{
    return function == "assignRole";
}

// FR-01: store the new role on the user's account
void ITAdministrator::assignRole(User* user, std::string role)
{
    if (user != nullptr && !role.empty())
    {
        user->setRole(role);
    }
}

std::string ITAdministrator::getEmployeeNumber() const
{
    return employeeNumber;
}

// userId,role,name,employeeNumber
std::string ITAdministrator::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(getUserId()), getRole(), getName(), employeeNumber });
}
