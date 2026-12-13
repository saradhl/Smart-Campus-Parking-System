#include "AuthController.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/AppealOfficer.h"
#include "../models/ITAdministrator.h"
#include "../models/UniversityManagement.h"

AuthController::AuthController(IdentityService* identityService, std::vector<User*>* users)
{
    this->identityService = identityService;
    this->users = users;
}

// FR-01: the University Identity System checks the password,
// then we look up the user's account and role in our system.
User* AuthController::login(int userId, std::string password)
{
    if (identityService == nullptr || !identityService->isAvailable())
    {
        return nullptr;   // NFR-AVL-01: sign-in temporarily unavailable
    }

    if (!identityService->verify(userId, password))
    {
        return nullptr;   // AT-01B: invalid credentials are rejected
    }

    User* user = findUser(userId);
    if (user != nullptr)
    {
        user->login();
    }
    return user;
}

bool AuthController::isSignInAvailable() const
{
    return identityService != nullptr && identityService->isAvailable();
}

bool AuthController::canAccess(User* currentUser, std::string function) const
{
    return currentUser != nullptr && currentUser->hasAccess(function);
}

// FR-01: the IT Administrator assigns roles.
// Each role belongs to one class (Driver, ParkingAdministrator, ...), and hasAccess()
// depends on the class. So:
//  - same class (e.g. Student -> Faculty): only the role text changes.
//  - different class (e.g. Staff -> SecurityOfficer): the account object is rebuilt
//    with the same userId and name, so permits/violations linked by userId stay linked.
bool AuthController::assignRole(User* currentUser, int targetUserId, std::string newRole)
{
    if (!canAccess(currentUser, "assignRole"))
    {
        return false;   // only the IT Administrator
    }

    std::string newClass = classOfRole(newRole);
    if (newClass.empty())
    {
        return false;   // unknown role
    }

    if (targetUserId == currentUser->getUserId())
    {
        return false;   // an administrator cannot change their own role
    }

    User* target = findUser(targetUserId);
    if (target == nullptr)
    {
        return false;
    }

    ITAdministrator* itAdmin = dynamic_cast<ITAdministrator*>(currentUser);
    if (itAdmin == nullptr)
    {
        return false;
    }

    if (classOfRole(target->getRole()) == newClass)
    {
        itAdmin->assignRole(target, newRole);
        return true;
    }

    // Different class: replace the account object
    User* rebuilt = createUser(target->getUserId(), target->getName(), newRole);
    if (rebuilt == nullptr)
    {
        return false;
    }
    for (size_t i = 0; i < users->size(); i++)
    {
        if ((*users)[i] == target)
        {
            (*users)[i] = rebuilt;
            delete target;
            return true;
        }
    }
    delete rebuilt;
    return false;
}

User* AuthController::findUser(int userId) const
{
    if (users == nullptr)
    {
        return nullptr;
    }
    for (User* user : *users)
    {
        if (user->getUserId() == userId)
        {
            return user;
        }
    }
    return nullptr;
}

// Which class a role name belongs to ("" = not a valid role)
std::string AuthController::classOfRole(std::string role)
{
    if (role == "Student" || role == "Faculty" || role == "Staff")
    {
        return "Driver";
    }
    if (role == "ParkingAdministrator" || role == "SecurityOfficer"
        || role == "AppealOfficer" || role == "ITAdministrator"
        || role == "UniversityManagement")
    {
        return role;
    }
    return "";
}

// Builds the right User subclass for a role (simple factory).
// Employee / badge numbers start empty for a rebuilt account.
User* AuthController::createUser(int userId, std::string name, std::string role)
{
    std::string userClass = classOfRole(role);

    if (userClass == "Driver")
    {
        return new Driver(userId, name, role, false, "");
    }
    if (userClass == "ParkingAdministrator")
    {
        return new ParkingAdministrator(userId, name, "");
    }
    if (userClass == "SecurityOfficer")
    {
        return new SecurityOfficer(userId, name, "");
    }
    if (userClass == "AppealOfficer")
    {
        return new AppealOfficer(userId, name, "");
    }
    if (userClass == "ITAdministrator")
    {
        return new ITAdministrator(userId, name, "");
    }
    if (userClass == "UniversityManagement")
    {
        return new UniversityManagement(userId, name);
    }
    return nullptr;
}
