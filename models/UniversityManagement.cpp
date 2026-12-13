#include "UniversityManagement.h"

UniversityManagement::UniversityManagement(int userId, std::string name)
    : User(userId, name, "UniversityManagement")
{
}

// FR-16: reports only
bool UniversityManagement::hasAccess(std::string function) const
{
    return function == "viewReport";
}
