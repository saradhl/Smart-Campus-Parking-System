#include "ReportController.h"
#include "../models/User.h"
#include "../models/Permit.h"
#include "../models/Violation.h"
#include "../models/ViolationType.h"
#include "../models/ParkingArea.h"
#include "../models/OccupancyRecord.h"
#include "../utils/CsvUtils.h"
#include <map>

ReportController::ReportController(DataStore* store)
{
    this->store = store;
}

std::string ReportController::generateReport(User* user, std::string type, std::string startDate,
    std::string endDate) const
{
    if (user == nullptr)
    {
        return "Access denied";
    }
    // User.viewReport() checks the role (FR-16) and the date range
    std::string header = user->viewReport(type, startDate, endDate);
    if (header == "Access denied" || header == "Invalid date range")
    {
        return header;
    }

    std::string report = "=== " + header + " ===\n";
    if (type == "Permits" || type == "All")
    {
        report += permitSection(startDate, endDate);
    }
    if (type == "Occupancy" || type == "All")
    {
        report += occupancySection(startDate, endDate);
    }
    if (type == "Violations" || type == "All")
    {
        report += violationSection(startDate, endDate);
    }
    return report;
}

// Permits that are valid at any time inside the range
std::string ReportController::permitSection(std::string startDate, std::string endDate) const
{
    std::map<std::string, int> byStatus;
    std::map<std::string, int> byType;
    int total = 0;
    for (Permit* permit : store->getPermits())
    {
        if (permit->getStartDate() <= endDate && startDate <= permit->getEndDate())
        {
            byStatus[permit->getStatus()]++;
            byType[permit->getPermitType()]++;
            total++;
        }
    }

    std::string text = "\n[Permits]\nTotal permits in range: " + std::to_string(total) + "\n";
    for (const auto& item : byType)
    {
        text += "  " + item.first + ": " + std::to_string(item.second) + "\n";
    }
    for (const auto& item : byStatus)
    {
        text += "  " + item.first + ": " + std::to_string(item.second) + "\n";
    }
    return text;
}

std::string ReportController::occupancySection(std::string startDate, std::string endDate) const
{
    std::string text = "\n[Parking occupancy]\n";
    bool anyReading = false;
    for (ParkingArea* area : store->getParkingAreas())
    {
        int readings = 0;
        int peak = 0;
        double percentTotal = 0;
        for (OccupancyRecord* record : store->getOccupancyRecords())
        {
            if (record->getAreaId() == area->getAreaId() && record->getDate() >= startDate
                && record->getDate() <= endDate && record->getTotalCapacity() > 0)
            {
                readings++;
                percentTotal += 100.0 * record->getOccupiedSpaces() / record->getTotalCapacity();
                if (record->getOccupiedSpaces() > peak)
                {
                    peak = record->getOccupiedSpaces();
                }
            }
        }
        if (readings == 0)
        {
            text += "  " + area->getName() + ": no sensor readings\n";
            continue;
        }
        anyReading = true;
        text += "  " + area->getName() + ": average " + CsvUtils::fromDouble(percentTotal / readings)
            + "% full, peak " + std::to_string(peak) + " of " + std::to_string(area->getTotalCapacity())
            + " spaces (" + std::to_string(readings) + " readings)\n";
    }
    if (!anyReading)
    {
        text += "  No sensor readings in this range.\n";
    }
    return text;
}

std::string ReportController::violationSection(std::string startDate, std::string endDate) const
{
    int total = 0;
    int unregistered = 0;
    double activeFines = 0;
    double cancelledFines = 0;
    std::map<std::string, int> byType;
    for (Violation* violation : store->getViolations())
    {
        if (violation->getDate() < startDate || violation->getDate() > endDate)
        {
            continue;
        }
        total++;
        if (violation->getStatus() == "Unregistered")
        {
            unregistered++;
        }
        if (violation->isFineActive())
        {
            activeFines += violation->getFineAmount();
        }
        else
        {
            cancelledFines += violation->getFineAmount();
        }
        std::string typeName = (violation->getType() != nullptr) ? violation->getType()->getName() : "Unknown type";
        byType[typeName]++;
    }

    std::string text = "\n[Recorded violations]\nTotal violations: " + std::to_string(total)
        + " (unregistered vehicles: " + std::to_string(unregistered) + ")\n";
    for (const auto& item : byType)
    {
        text += "  " + item.first + ": " + std::to_string(item.second) + "\n";
    }
    text += "  Active fines: " + CsvUtils::fromDouble(activeFines) + " EGP\n";
    text += "  Cancelled by appeal: " + CsvUtils::fromDouble(cancelledFines) + " EGP\n";
    return text;
}
