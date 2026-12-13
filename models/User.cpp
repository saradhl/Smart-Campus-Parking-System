#include "User.h"
#include "../utils/CsvUtils.h"

User::User(int userId,
    std::string name,
    std::string role)
{
    this->userId = userId;
    this->name = name;
    this->role = role;
}

User::~User()
{
}

// FR-01: called by AuthController after the University Identity System
// has accepted the user's credentials.
bool User::login()
{
    return true;
}

// FR-16: the report numbers come from ReportController (Part 2).
// Here we only check the role and describe the requested report.
std::string User::viewReport(std::string type,
    std::string startDate,
    std::string endDate) const
{
    if (!hasAccess("viewReport"))
    {
        return "Access denied";
    }

    if (startDate > endDate)
    {
        return "Invalid date range";
    }

    return type + " report from " + startDate + " to " + endDate;
}

int User::getUserId() const
{
    return userId;
}

std::string User::getName() const
{
    return name;
}

std::string User::getRole() const
{
    return role;
}

void User::setRole(std::string role)
{
    this->role = role;
}

std::string User::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(userId), role, name });
}
