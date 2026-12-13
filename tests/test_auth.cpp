#include "doctest.h"
#include <vector>
#include "../models/User.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/ITAdministrator.h"
#include "../models/UniversityManagement.h"
#include "../services/IdentityService.h"
#include "../controllers/AuthController.h"
#include "../utils/DateUtils.h"

// Builds a small set of accounts for each test
struct AuthFixture {
    std::vector<User*> users;
    IdentityService identityService;
    AuthController authController;

    AuthFixture() : authController(&identityService, &users)
    {
        users.push_back(new Driver(1001, "U1", "Staff", false, ""));
        users.push_back(new ParkingAdministrator(2001, "Test Admin", "EMP-1"));
        users.push_back(new SecurityOfficer(3001, "Test Officer", "BDG-1"));
        users.push_back(new ITAdministrator(5001, "Test IT", "EMP-5"));
        users.push_back(new UniversityManagement(6001, "Test Management"));
        for (User* user : users)
        {
            identityService.addAccount(user->getUserId(), "1234");
        }
    }

    ~AuthFixture()
    {
        for (User* user : users)
        {
            delete user;
        }
    }
};

// AT-01A: The IT Administrator assigns the Student role to U1. The identity service
// accepts U1's credentials. U1 attempts to review a permit.
// Expected: U1 signs in and can access Student functions. Access to permit review is denied.
TEST_CASE_FIXTURE(AuthFixture, "AT-01A Authenticate and enforce assigned roles")
{
    User* itAdmin = authController.findUser(5001);
    REQUIRE(authController.assignRole(itAdmin, 1001, "Student"));

    User* user = authController.login(1001, "1234");

    REQUIRE(user != nullptr);
    CHECK(user->getRole() == "Student");
    CHECK(authController.canAccess(user, "submitPermitApplication"));
    CHECK(authController.canAccess(user, "registerVehicle"));
    CHECK_FALSE(authController.canAccess(user, "approvePermit"));
    CHECK_FALSE(authController.canAccess(user, "rejectPermit"));
    CHECK_FALSE(authController.canAccess(user, "assignRole"));
}

// AT-01B: The identity service rejects the credentials supplied by U1.
// Expected: sign-in is denied and no authenticated session is created.
TEST_CASE_FIXTURE(AuthFixture, "AT-01B Reject invalid credentials")
{
    CHECK(authController.login(1001, "wrong") == nullptr);
    CHECK(authController.login(9999, "1234") == nullptr);
}

// NFR-AVL-01: when the identity system is down, sign-in is unavailable
TEST_CASE_FIXTURE(AuthFixture, "NFR-AVL-01 Sign-in unavailable when identity system is down")
{
    identityService.setAvailable(false);

    CHECK_FALSE(authController.isSignInAvailable());
    CHECK(authController.login(1001, "1234") == nullptr);
}

// AT-16A (access part): Parking Administrator and University Management can view
// reports for May 1-7; the Student is denied. The report numbers are tested with
// ReportController (Part 2).
TEST_CASE_FIXTURE(AuthFixture, "AT-16A Show date-filtered reports to authorized roles (access)")
{
    User* admin = authController.findUser(2001);
    User* management = authController.findUser(6001);
    User* student = authController.findUser(1001);
    User* officer = authController.findUser(3001);

    CHECK(admin->viewReport("Permits", "2026-05-01", "2026-05-07")
        == "Permits report from 2026-05-01 to 2026-05-07");
    CHECK(admin->viewReport("Permits", "2026-05-01", "2026-05-07") != "Access denied");
    CHECK(management->viewReport("Permits", "2026-05-01", "2026-05-07") != "Access denied");
    CHECK(student->viewReport("Permits", "2026-05-01", "2026-05-07") == "Access denied");
    CHECK(officer->viewReport("Permits", "2026-05-01", "2026-05-07") == "Access denied");
}

// FR-01: the IT Administrator assigns roles; other roles cannot
TEST_CASE_FIXTURE(AuthFixture, "FR-01 Only the IT Administrator can assign roles")
{
    User* itAdmin = authController.findUser(5001);
    User* student = authController.findUser(1001);

    CHECK_FALSE(authController.assignRole(student, 2001, "Student"));

    // same class: Staff -> Faculty keeps the same Driver object
    CHECK(authController.assignRole(itAdmin, 1001, "Faculty"));
    CHECK(authController.findUser(1001) == student);
    CHECK(student->getRole() == "Faculty");

    // different class: Faculty -> SecurityOfficer rebuilds the account with the same ID
    CHECK(authController.assignRole(itAdmin, 1001, "SecurityOfficer"));
    User* rebuilt = authController.findUser(1001);
    REQUIRE(rebuilt != nullptr);
    CHECK(rebuilt->getRole() == "SecurityOfficer");
    CHECK(rebuilt->getName() == "U1");
    CHECK(authController.canAccess(rebuilt, "recordViolation"));
    CHECK_FALSE(authController.canAccess(rebuilt, "submitPermitApplication"));

    // unknown role and own role are refused
    CHECK_FALSE(authController.assignRole(itAdmin, 2001, "Pilot"));
    CHECK_FALSE(authController.assignRole(itAdmin, 5001, "Student"));
}

TEST_CASE("DateUtils works with the team formats")
{
    CHECK(DateUtils::isValidDate("2026-12-16"));
    CHECK_FALSE(DateUtils::isValidDate("2026-02-30"));
    CHECK_FALSE(DateUtils::isValidDate("16-12-2026"));
    CHECK(DateUtils::isValidDateTime("2026-12-16 09:30:00"));
    CHECK_FALSE(DateUtils::isValidDateTime("2026-12-16 09:30"));

    CHECK(DateUtils::daysBetween("2026-12-16", "2027-01-15") == 30);
    CHECK(DateUtils::addDays("2026-12-30", 3) == "2027-01-02");
    CHECK(DateUtils::minutesBetween("2026-12-16 23:50:00", "2026-12-17 00:20:00") == 30);
    CHECK(DateUtils::addMinutes("2026-12-16 23:50:00", 30) == "2026-12-17 00:20:00");

    CHECK(DateUtils::isValidDate(DateUtils::today()));
    CHECK(DateUtils::isValidDateTime(DateUtils::now()));
}
