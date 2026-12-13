#pragma once
#include <string>
#include "User.h"

// FR-16 / AT-16A: University Management can view reports.
// Added in the refined design (Phase 3): the role exists in the requirements
// and in the use case diagram, but it had no class in the Phase 2 class diagram.
class UniversityManagement : public User {
public:
    UniversityManagement(int userId, std::string name);

    // FR-01 / FR-16: University Management can only view reports
    bool hasAccess(std::string function) const override;
};
