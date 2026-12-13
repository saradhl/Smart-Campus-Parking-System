#include "doctest.h"
#include "TestSystem.h"

// AT-02A: U1 has one vehicle. Register P2, then change its color.
TEST_CASE_FIXTURE(SystemFixture, "AT-02A Register and update vehicle details")
{
    Driver* u1 = driver(1001);
    REQUIRE(vehicles.getVehiclesOf(u1).size() == 1);

    CHECK(vehicles.registerVehicle(u1, "P2-100", "Kia", "Picanto", "Blue").success);
    REQUIRE(vehicles.getVehiclesOf(u1).size() == 2);

    Vehicle* p2 = vehicles.findByPlate("P2-100");
    REQUIRE(p2 != nullptr);
    CHECK(p2->getOwnerId() == 1001);
    CHECK(vehicles.updateVehicle(u1, p2, "Kia", "Picanto", "Green").success);
    CHECK(p2->getColor() == "Green");
}

// AT-02B: a third vehicle, a plate of U2, and a missing model are all rejected
TEST_CASE_FIXTURE(SystemFixture, "AT-02B Enforce vehicle limits and uniqueness")
{
    Driver* u1 = driver(1001);
    REQUIRE(vehicles.registerVehicle(u1, "P2-100", "Kia", "Picanto", "Blue").success);
    size_t total = store.getVehicles().size();

    CHECK_FALSE(vehicles.registerVehicle(u1, "P3-200", "Fiat", "Tipo", "Red").success);      // third vehicle
    CHECK_FALSE(vehicles.registerVehicle(driver(1003), "xyz-789", "BMW", "X1", "Black").success); // U2's plate
    CHECK_FALSE(vehicles.registerVehicle(driver(1003), "NEW-300", "BMW", "", "Black").success);   // no model

    CHECK(store.getVehicles().size() == total);
    CHECK(vehicles.findByPlate("XYZ-789")->getOwnerId() == 1002);
}

// AT-03A: Student, Faculty and Staff submit a new application and a renewal;
// disability priority with proof is attached, without proof it is rejected.
TEST_CASE_FIXTURE(SystemFixture, "AT-03A Submit semester applications and renewals")
{
    Semester spring = semester("Spring 2027");
    REQUIRE(spring.name == "Spring 2027");

    // Student
    Vehicle* studentCar = vehicles.getVehiclesOf(driver(1001))[0];
    CHECK(permits.submitApplication(driver(1001), studentCar, spring, false, "").success);
    // Faculty
    Vehicle* facultyCar = vehicles.getVehiclesOf(driver(1002))[0];
    CHECK(permits.submitApplication(driver(1002), facultyCar, spring, false, "").success);
    // Staff: renewal of last semester's expired permit
    Permit* oldPermit = store.findPermit(3);
    CHECK(permits.renewPermit(driver(1003), oldPermit, spring).success);
    CHECK(oldPermit->getStatus() == "Pending");
    CHECK(oldPermit->getStartDate() == spring.startDate);
    CHECK(oldPermit->getEndDate() == spring.endDate);

    // Disability priority: without proof rejected, with proof attached for review
    REQUIRE(vehicles.registerVehicle(driver(1003), "STF-200", "Kia", "Cerato", "White").success);
    Vehicle* staffCar2 = vehicles.findByPlate("STF-200");
    CHECK_FALSE(permits.submitApplication(driver(1003), staffCar2, spring, true, "").success);
    CHECK(permits.submitApplication(driver(1003), staffCar2, spring, true, "mona_proof.pdf").success);
    CHECK(driver(1003)->getDisabilityProof() == "mona_proof.pdf");
    CHECK(permits.needsProofReview(staffCar2->getPermits().back()));
}

// AT-03B: a visitor permit for V1 on the selected day, valid for that day only
TEST_CASE_FIXTURE(SystemFixture, "AT-03B Issue a one-day visitor permit")
{
    CHECK(permits.issueVisitorPermit(admin(), "V1-777", "Honda", "Civic", "Gray", "2026-12-13").success);
    Vehicle* v1 = vehicles.findByPlate("V1-777");
    REQUIRE(v1 != nullptr);
    Permit* permit = v1->getPermits().back();
    CHECK(permit->getPermitType() == "Visitor");
    CHECK(permit->getStatus() == "Approved");
    CHECK(permit->getStartDate() == "2026-12-13");
    CHECK(permit->getEndDate() == "2026-12-13");
    CHECK(gate.validateEntry("V1-777"));

    DateUtils::advanceClock(24 * 60);   // next day
    CHECK_FALSE(gate.validateEntry("V1-777"));
}

// AT-04A: the administrator checks the uploaded proof, then approves
TEST_CASE_FIXTURE(SystemFixture, "AT-04A Review an application and disability proof")
{
    Permit* application = store.findPermit(4);   // Nour, with proof
    REQUIRE(permits.needsProofReview(application));
    CHECK(permits.viewDisabilityProof(admin(), driver(1004)) == "nour_medical_report.pdf");

    CHECK_FALSE(permits.approve(admin(), application).success);   // proof must be reviewed first
    CHECK(permits.reviewProof(admin(), application, true).success);
    CHECK(permits.approve(admin(), application).success);
    CHECK(application->getStatus() == "Approved");
    CHECK(driver(1004)->getHasDisabilityPriority());
}

// NFR-SEC-01: only the owner and the Parking Administrator can view the proof
TEST_CASE_FIXTURE(SystemFixture, "NFR-SEC-01 Disability proof privacy")
{
    CHECK(permits.viewDisabilityProof(driver(1004), driver(1004)) == "nour_medical_report.pdf");
    CHECK(permits.viewDisabilityProof(admin(), driver(1004)) == "nour_medical_report.pdf");
    CHECK(permits.viewDisabilityProof(officer(), driver(1004)) == "Access denied");
    CHECK(permits.viewDisabilityProof(driver(1001), driver(1004)) == "Access denied");
}

// AT-04B: a blank rejection is blocked; with a reason it is saved
TEST_CASE_FIXTURE(SystemFixture, "AT-04B Require a rejection reason")
{
    Permit* application = store.findPermit(4);
    REQUIRE(permits.reviewProof(admin(), application, true).success);

    CHECK_FALSE(permits.reject(admin(), application, "   ").success);
    CHECK(application->getStatus() == "Pending");

    CHECK(permits.reject(admin(), application, "Vehicle documents expired").success);
    CHECK(application->getStatus() == "Rejected");
    CHECK(application->getRejectionReason() == "Vehicle documents expired");
}

// AT-06A: approved semester and visitor permits within their dates -> Allow
TEST_CASE_FIXTURE(SystemFixture, "AT-06A Validate approved permits within their dates")
{
    REQUIRE(permits.issueVisitorPermit(admin(), "V1-777", "Honda", "Civic", "Gray", "2026-12-13").success);

    CHECK(gate.validateEntry("ABC-123"));   // semester permit
    CHECK(gate.validateEntry("V1-777"));    // visitor permit
    CHECK(gate.checkPermitStatus(officer(), "ABC-123").find("VALID - Semester") == 0);
    CHECK(gate.checkPermitStatus(officer(), "V1-777").find("VALID - Visitor") == 0);
}

// AT-06B: unknown, Pending, Rejected, before start date and after end date -> Deny
TEST_CASE_FIXTURE(SystemFixture, "AT-06B Deny invalid permits")
{
    CHECK_FALSE(gate.validateEntry("NOPE-404"));    // unknown
    CHECK_FALSE(gate.validateEntry("NTR-321"));     // Pending

    Permit* application = store.findPermit(4);
    REQUIRE(permits.reviewProof(admin(), application, true).success);
    REQUIRE(permits.reject(admin(), application, "Incomplete").success);
    CHECK_FALSE(gate.validateEntry("NTR-321"));     // Rejected

    REQUIRE(vehicles.registerVehicle(driver(1003), "STF-200", "Kia", "Cerato", "White").success);
    REQUIRE(permits.submitApplication(driver(1003), vehicles.findByPlate("STF-200"), semester("Spring 2027"), false, "").success);
    REQUIRE(permits.approve(admin(), vehicles.findByPlate("STF-200")->getPermits().back()).success);
    CHECK_FALSE(gate.validateEntry("STF-200"));     // Approved, before start date

    CHECK_FALSE(gate.validateEntry("MNA-456"));     // Approved, after end date
    CHECK(store.findPermit(3)->getStatus() == "Expired");
}

// AT-06C: identity service down -> the gate still allows a stored, approved permit
TEST_CASE_FIXTURE(SystemFixture, "AT-06C Validate during an identity-service outage")
{
    identity.setAvailable(false);
    CHECK_FALSE(auth.isSignInAvailable());
    CHECK(gate.validateEntry("ABC-123"));
}
