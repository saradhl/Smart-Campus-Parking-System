#include "doctest.h"
#include "TestSystem.h"
#include "../utils/CsvUtils.h"
#include <cstdio>

// AT-15A: permit decision, violation, appeal decision and waiting-list offer -> in-app notifications
TEST_CASE_FIXTURE(SystemFixture, "AT-15A Deliver event notifications in-app")
{
    Permit* application = store.findPermit(4);
    REQUIRE(permits.reviewProof(admin(), application, true).success);
    REQUIRE(permits.approve(admin(), application).success);
    CHECK(hasNotification(1004, "was Approved"));

    REQUIRE(violations.recordViolation(officer(), "XYZ-789", store.findViolationType(1), "").success);
    CHECK(hasNotification(1002, "A violation was recorded"));

    REQUIRE(appeals.submitAppeal(driver(1001), store.findViolation(1), "receipt.pdf").success);
    REQUIRE(appeals.decide(appealOfficer(), store.findAppealForViolation(1), false, "No permit").success);
    CHECK(hasNotification(1001, "was Rejected"));

    REQUIRE(areas.receiveSensorUpdate(1, 29).success);
    CHECK(hasNotification(1003, "A space is free"));

    for (Notification* n : store.getNotifications())
    {
        CHECK(n->getCreatedAt() == DateUtils::now());   // delivered at once (NFR-PERF-04)
    }
}

// AT-16A: data inside and outside May 1-7; admin and management see the range, the student is denied
TEST_CASE_FIXTURE(SystemFixture, "AT-16A Show date-filtered reports to authorized roles")
{
    // inside May 1-7
    store.getOccupancyRecords().push_back(new OccupancyRecord("2026-05-03 09:00:00", 1, 27, 30));
    Violation* inside = new Violation(Violation::generateId(), "ABC-123", "2026-05-04 10:00:00", store.findViolationType(1));
    inside->calculateFine();
    inside->linkToVehicle(1, 1001);
    store.getViolations().push_back(inside);
    Permit* mayVisitor = new Permit(Permit::generateId(), "Visitor", "2026-05-05", "2026-05-05", 2, 0);
    mayVisitor->approveApplication();
    store.getPermits().push_back(mayVisitor);
    // outside May 1-7
    store.getOccupancyRecords().push_back(new OccupancyRecord("2026-05-09 09:00:00", 1, 10, 30));

    User* management = store.findUser(6001);
    std::string adminReport = reports.generateReport(admin(), "All", "2026-05-01", "2026-05-07");
    std::string managementReport = reports.generateReport(management, "All", "2026-05-01", "2026-05-07");

    CHECK(adminReport.find("Total permits in range: 2") != std::string::npos);   // Spring 2026 + visitor
    CHECK(adminReport.find("Lot A - Main Gate: average 90.00% full, peak 27 of 30 spaces (1 readings)") != std::string::npos);
    CHECK(adminReport.find("Total violations: 1 ") != std::string::npos);
    CHECK(managementReport == adminReport);
    CHECK(reports.generateReport(driver(1001), "All", "2026-05-01", "2026-05-07") == "Access denied");
}

// Data Management: everything saved to CSV comes back the same, with links rebuilt
TEST_CASE_FIXTURE(SystemFixture, "Data storage: save and load CSV files")
{
    REQUIRE(appeals.submitAppeal(driver(1001), store.findViolation(1), "receipt, with a comma \"and quotes\"").success);
    std::string folder = "test_data_tmp";
    REQUIRE(store.save(folder));

    DataStore loaded;
    REQUIRE(loaded.load(folder));
    CHECK(loaded.getUsers().size() == store.getUsers().size());
    CHECK(loaded.getVehicles().size() == store.getVehicles().size());
    CHECK(loaded.getPermits().size() == store.getPermits().size());
    CHECK(loaded.getViolations().size() == store.getViolations().size());
    CHECK(loaded.getWaitingListEntries().size() == store.getWaitingListEntries().size());

    // polymorphism: each user comes back as the right class
    CHECK(dynamic_cast<Driver*>(loaded.findUser(1002)) != nullptr);
    CHECK(loaded.findDriver(1002)->getHasDisabilityPriority());
    CHECK(dynamic_cast<UniversityManagement*>(loaded.findUser(6001)) != nullptr);

    // links rebuilt from IDs
    CHECK(loaded.findVehicleByPlate("ABC-123")->getPermits().size() == 1);
    Appeal* appeal = loaded.getAppeals()[0];
    CHECK(appeal->getViolation() == loaded.findViolation(1));
    CHECK(appeal->getEvidence() == "receipt, with a comma \"and quotes\"");
    CHECK(loaded.findViolation(1)->getType() == loaded.findViolationType(1));

    // clean up the test files
    const char* files[] = { "users", "vehicles", "permits", "violation_types", "violations", "appeals",
        "parking_areas", "waiting_list", "notifications", "occupancy" };
    for (const char* name : files)
    {
        std::remove((folder + "/" + name + ".csv").c_str());
    }
    std::remove(folder.c_str());
}

TEST_CASE("CsvUtils keeps commas and quotes inside fields")
{
    std::vector<std::string> fields = { "1", "Hello, world", "She said \"hi\"", "" };
    CHECK(CsvUtils::split(CsvUtils::join(fields)) == fields);
}
