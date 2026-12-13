#pragma once
#include <string>
#include "../storage/DataStore.h"

class User;

// FR-16 / AT-16A: permit counts, parking occupancy and recorded violations
// for a date range. Only Parking Administrator and University Management.
class ReportController {
private:
    DataStore* store;

    std::string permitSection(std::string startDate, std::string endDate) const;
    std::string occupancySection(std::string startDate, std::string endDate) const;
    std::string violationSection(std::string startDate, std::string endDate) const;

public:
    ReportController(DataStore* store);

    // type: "Permits", "Occupancy", "Violations" or "All"
    std::string generateReport(User* user, std::string type, std::string startDate, std::string endDate) const;
};
