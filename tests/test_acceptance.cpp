#include "doctest.h"
#include "../storage/DataStore.h"
#include "../services/IdentityService.h"
#include "../models/User.h"
#include "../models/Permit.h"
#include "../models/ParkingAdministrator.h"
#include "../controllers/AuthController.h"
#include "../controllers/NotificationController.h"
#include "../controllers/PermitController.h"

// The system with the sample data, in memory (no files are written)
struct TestSystem {
    DataStore store;
    IdentityService identity;
    AuthController auth;
    NotificationController notifications;
    PermitController permits;

    TestSystem() : auth(&identity, &store.getUsers()), notifications(&store), permits(&store, &notifications)
    {
        store.seedSampleData();
        for (User* user : store.getUsers())
        {
            identity.addAccount(user->getUserId(), "1234");
        }
    }
};

// AT-01A: The IT Administrator assigns the Student role to U1. The identity service
// accepts U1's credentials. U1 attempts to review a permit.
// Expected: U1 signs in and can access Student functions. Access to permit review is denied.
TEST_CASE_FIXTURE(TestSystem, "AT-01A Authenticate and enforce assigned roles")
{
    User* itAdmin = auth.findUser(5001);
    REQUIRE(auth.assignRole(itAdmin, 1003, "Student"));   // U1 = Mona (Staff)

    User* u1 = auth.login(1003, "1234");

    REQUIRE(u1 != nullptr);
    CHECK(u1->getRole() == "Student");
    CHECK(auth.canAccess(u1, "submitPermitApplication"));
    CHECK_FALSE(auth.canAccess(u1, "approvePermit"));
    CHECK_FALSE(auth.canAccess(u1, "rejectPermit"));
}

// AT-01B: The identity service rejects the credentials supplied by U1.
// Expected: sign-in is denied and no authenticated session is created.
TEST_CASE_FIXTURE(TestSystem, "AT-01B Reject invalid credentials")
{
    CHECK(auth.login(1001, "wrong") == nullptr);
    CHECK(auth.login(9999, "1234") == nullptr);
}

// AT-04B: The Parking Administrator attempts to reject a pending application
// first with a blank reason, then with a reason.
// Expected: the blank rejection is blocked. The second attempt saves Rejected status and the reason.
TEST_CASE_FIXTURE(TestSystem, "AT-04B Require a rejection reason")
{
    ParkingAdministrator* admin = dynamic_cast<ParkingAdministrator*>(store.findUser(2001));
    Permit* application = store.findPermit(4);   // Nour's pending application
    REQUIRE(application->getStatus() == "Pending");

    CHECK_FALSE(permits.reject(admin, application, "").success);
    CHECK(application->getStatus() == "Pending");

    CHECK(permits.reject(admin, application, "Vehicle documents expired").success);
    CHECK(application->getStatus() == "Rejected");
    CHECK(application->getRejectionReason() == "Vehicle documents expired");
}
