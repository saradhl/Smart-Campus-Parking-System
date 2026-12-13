#pragma once
#include <string>
#include <vector>
#include "../models/User.h"
#include "../services/IdentityService.h"

// FR-01: sign-in through the University Identity System,
// role assignment by the IT Administrator, and role-based access.
class AuthController {
private:
    IdentityService* identityService;
    std::vector<User*>* users;   // the list of accounts (will come from DataStore, Part 4)

public:
    AuthController(IdentityService* identityService, std::vector<User*>* users);

    // FR-01 / AT-01A / AT-01B
    // Returns the signed-in user, or nullptr when the credentials are wrong
    // or the identity system is unavailable.
    User* login(int userId, std::string password);

    // NFR-AVL-01: the view uses this to show "temporarily unavailable"
    bool isSignInAvailable() const;

    // FR-01: only a user with access to "assignRole" (IT Administrator) can change roles.
    // Returns false when access is denied, the user is not found, or the role is not valid.
    bool assignRole(User* currentUser, int targetUserId, std::string newRole);

    // FR-01: role-based access check used by every menu option
    bool canAccess(User* currentUser, std::string function) const;

    User* findUser(int userId) const;

    // Role helpers (also useful for DataStore when loading users from CSV)
    static std::string classOfRole(std::string role);
    static User* createUser(int userId, std::string name, std::string role);
};
