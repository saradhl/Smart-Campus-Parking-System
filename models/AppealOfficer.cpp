#include "AppealOfficer.h"
#include "Appeal.h"
#include "../utils/CsvUtils.h"

AppealOfficer::AppealOfficer(int userId,
    std::string name,
    std::string employeeNumber)
    : User(userId, name, "AppealOfficer")
{
    this->employeeNumber = employeeNumber;
}

// FR-01: functions an appeal officer may use
bool AppealOfficer::hasAccess(std::string function) const
{
    return function == "acceptAppeal"
        || function == "rejectAppeal"
        || function == "viewNotifications";
}

void AppealOfficer::acceptAppeal(Appeal* appeal, std::string reason)
{
    if (appeal != nullptr)
    {
        appeal->accept(reason);
    }
}

void AppealOfficer::rejectAppeal(Appeal* appeal, std::string reason)
{
    if (appeal != nullptr)
    {
        appeal->reject(reason);
    }
}

std::string AppealOfficer::getEmployeeNumber() const
{
    return employeeNumber;
}

// userId,role,name,employeeNumber
std::string AppealOfficer::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(getUserId()), getRole(), getName(), employeeNumber });
}
