#include "DataStore.h"
#include "../models/User.h"
#include "../models/Driver.h"
#include "../models/ParkingAdministrator.h"
#include "../models/SecurityOfficer.h"
#include "../models/AppealOfficer.h"
#include "../models/ITAdministrator.h"
#include "../models/UniversityManagement.h"
#include "../models/Vehicle.h"
#include "../models/Permit.h"
#include "../models/ViolationType.h"
#include "../models/Violation.h"
#include "../models/Appeal.h"
#include "../models/ParkingArea.h"
#include "../models/WaitingListEntry.h"
#include "../models/Notification.h"
#include "../models/OccupancyRecord.h"
#include "../utils/CsvUtils.h"
#include "../utils/DateUtils.h"
#include <fstream>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

namespace {

    void makeFolder(const std::string& folder)
    {
#ifdef _WIN32
        _mkdir(folder.c_str());
#else
        mkdir(folder.c_str(), 0755);
#endif
    }

    // Reads all rows of a CSV file (without the header row)
    bool readRows(const std::string& path, std::vector<std::vector<std::string>>& rows)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            return false;
        }
        std::string line;
        bool header = true;
        while (std::getline(file, line))
        {
            if (header)
            {
                header = false;
                continue;
            }
            if (!CsvUtils::trim(line).empty())
            {
                rows.push_back(CsvUtils::split(line));
            }
        }
        return true;
    }

    template <typename T>
    bool writeRows(const std::string& path, const std::string& header, const std::vector<T*>& items)
    {
        std::ofstream file(path);
        if (!file.is_open())
        {
            return false;
        }
        file << header << "\n";
        for (T* item : items)
        {
            file << item->toCSV() << "\n";
        }
        return true;
    }

    template <typename T>
    void loadRows(const std::string& path, std::vector<T*>& items)
    {
        std::vector<std::vector<std::string>> rows;
        readRows(path, rows);
        for (const std::vector<std::string>& row : rows)
        {
            T* item = T::fromCSV(row);
            if (item != nullptr)
            {
                items.push_back(item);
            }
        }
    }

    template <typename T>
    void deleteAll(std::vector<T*>& items)
    {
        for (T* item : items)
        {
            delete item;
        }
        items.clear();
    }
}

DataStore::DataStore()
{
}

DataStore::~DataStore()
{
    clear();
}

void DataStore::clear()
{
    deleteAll(users);
    deleteAll(vehicles);
    deleteAll(permits);
    deleteAll(violationTypes);
    deleteAll(violations);
    deleteAll(appeals);
    deleteAll(parkingAreas);
    deleteAll(waitingListEntries);
    deleteAll(notifications);
    deleteAll(occupancyRecords);
}

bool DataStore::load(std::string folder)
{
    std::vector<std::vector<std::string>> userRows;
    if (!readRows(folder + "/users.csv", userRows) || userRows.empty())
    {
        return false;
    }

    clear();
    for (const std::vector<std::string>& row : userRows)
    {
        User* user = userFromCSV(row);
        if (user != nullptr)
        {
            users.push_back(user);
        }
    }
    loadRows(folder + "/vehicles.csv", vehicles);
    loadRows(folder + "/permits.csv", permits);
    loadRows(folder + "/violation_types.csv", violationTypes);
    loadRows(folder + "/violations.csv", violations);
    loadRows(folder + "/appeals.csv", appeals);
    loadRows(folder + "/parking_areas.csv", parkingAreas);
    loadRows(folder + "/waiting_list.csv", waitingListEntries);
    loadRows(folder + "/notifications.csv", notifications);
    loadRows(folder + "/occupancy.csv", occupancyRecords);
    linkObjects();
    return true;
}

bool DataStore::save(std::string folder) const
{
    makeFolder(folder);
    bool ok = writeRows(folder + "/users.csv", "userId,role,name,extra1,extra2", users);
    ok = writeRows(folder + "/vehicles.csv", "vehicleId,ownerId,plateNumber,make,model,color", vehicles) && ok;
    ok = writeRows(folder + "/permits.csv",
        "permitId,permitType,status,startDate,endDate,rejectionReason,vehicleId,applicantId", permits) && ok;
    ok = writeRows(folder + "/violation_types.csv", "typeId,name,description,amount", violationTypes) && ok;
    ok = writeRows(folder + "/violations.csv",
        "violationId,plateNumber,dateTime,fineAmount,status,typeId,vehicleId,ownerId", violations) && ok;
    ok = writeRows(folder + "/appeals.csv",
        "appealId,submissionDate,evidence,status,decisionReason,violationId,driverId,reminderSent", appeals) && ok;
    ok = writeRows(folder + "/parking_areas.csv",
        "areaId,name,totalCapacity,availableSpaces,lastHeartbeat", parkingAreas) && ok;
    ok = writeRows(folder + "/waiting_list.csv",
        "entryId,driverId,areaId,requestTime,priorityLevel,status,offerTime", waitingListEntries) && ok;
    ok = writeRows(folder + "/notifications.csv",
        "notificationId,recipientId,type,content,createdAt,isRead", notifications) && ok;
    ok = writeRows(folder + "/occupancy.csv", "dateTime,areaId,occupiedSpaces,totalCapacity", occupancyRecords) && ok;
    return ok;
}

// users.csv: userId,role,name,extra1,extra2 (extra fields depend on the role class)
User* DataStore::userFromCSV(const std::vector<std::string>& fields) const
{
    if (fields.size() < 3)
    {
        return nullptr;
    }
    int userId = CsvUtils::toInt(fields[0]);
    std::string role = fields[1];
    std::string name = fields[2];
    std::string extra1 = fields.size() > 3 ? fields[3] : "";
    std::string extra2 = fields.size() > 4 ? fields[4] : "";

    if (role == "Student" || role == "Faculty" || role == "Staff")
    {
        return new Driver(userId, name, role, CsvUtils::toBool(extra1), extra2);
    }
    if (role == "ParkingAdministrator")
    {
        return new ParkingAdministrator(userId, name, extra1);
    }
    if (role == "SecurityOfficer")
    {
        return new SecurityOfficer(userId, name, extra1);
    }
    if (role == "AppealOfficer")
    {
        return new AppealOfficer(userId, name, extra1);
    }
    if (role == "ITAdministrator")
    {
        return new ITAdministrator(userId, name, extra1);
    }
    if (role == "UniversityManagement")
    {
        return new UniversityManagement(userId, name);
    }
    return nullptr;
}

// Rebuilds the in-memory links from the IDs saved in the CSV files
void DataStore::linkObjects()
{
    for (Permit* permit : permits)
    {
        Vehicle* vehicle = findVehicle(permit->getVehicleId());
        if (vehicle != nullptr)
        {
            vehicle->addPermit(permit);
        }
    }
    for (Violation* violation : violations)
    {
        violation->setType(findViolationType(violation->getTypeId()));
    }
    for (Appeal* appeal : appeals)
    {
        appeal->setViolation(findViolation(appeal->getViolationId()));
    }
}

void DataStore::seedSampleData()
{
    clear();
    std::string today = DateUtils::today();

    // Users (passwords are kept by the University Identity System, not here)
    users.push_back(new Driver(1001, "Ahmed Hassan", "Student", false, ""));
    users.push_back(new Driver(1002, "Omar Khaled", "Faculty", true, "omar_disability_card.pdf"));
    users.push_back(new Driver(1003, "Mona Ali", "Staff", false, ""));
    users.push_back(new Driver(1004, "Nour Tarek", "Student", false, "nour_medical_report.pdf"));
    users.push_back(new ParkingAdministrator(2001, "Hana Mostafa", "EMP-2001"));
    users.push_back(new SecurityOfficer(3001, "Youssef Nabil", "BDG-3001"));
    users.push_back(new AppealOfficer(4001, "Laila Samir", "EMP-4001"));
    users.push_back(new ITAdministrator(5001, "Karim Adel", "EMP-5001"));
    users.push_back(new UniversityManagement(6001, "Dr. Nadia Fathy"));

    // Vehicles
    vehicles.push_back(new Vehicle(1, "ABC-123", "Toyota", "Corolla", "White", 1001));
    vehicles.push_back(new Vehicle(2, "XYZ-789", "Hyundai", "Elantra", "Black", 1002));
    vehicles.push_back(new Vehicle(3, "MNA-456", "Kia", "Rio", "Red", 1003));
    vehicles.push_back(new Vehicle(4, "NTR-321", "Nissan", "Sunny", "Silver", 1004));

    // Permits: two approved for this semester, one from last semester (expires when checked),
    // one pending with a disability proof waiting for review
    Permit* p1 = new Permit(1, "Semester", "2026-09-01", "2027-01-31", 1, 1001);
    Permit* p2 = new Permit(2, "Semester", "2026-09-01", "2027-01-31", 2, 1002);
    Permit* p3 = new Permit(3, "Semester", "2026-02-01", "2026-06-30", 3, 1003);
    Permit* p4 = new Permit(4, "Semester", "2026-09-01", "2027-01-31", 4, 1004);
    p1->approveApplication();
    p2->approveApplication();
    p3->approveApplication();
    permits.push_back(p1);
    permits.push_back(p2);
    permits.push_back(p3);
    permits.push_back(p4);

    // Violation types and fines (EGP)
    ViolationType* noPermit = new ViolationType(1, "Parking without a valid permit", "No valid permit displayed", 200);
    ViolationType* disabledSpace = new ViolationType(2, "Parking in a disability space", "No disability priority", 500);
    ViolationType* blocking = new ViolationType(3, "Blocking another vehicle", "Vehicle blocks a lane or a car", 150);
    violationTypes.push_back(noPermit);
    violationTypes.push_back(disabledSpace);
    violationTypes.push_back(blocking);

    // Violations: one that can still be appealed, one too old to appeal, one unregistered plate
    Violation* v1 = new Violation(1, "ABC-123", DateUtils::addDays(today, -2) + " 09:15:00", noPermit);
    v1->calculateFine();
    v1->linkToVehicle(1, 1001);
    Violation* v2 = new Violation(2, "ABC-123", DateUtils::addDays(today, -12) + " 14:00:00", blocking);
    v2->calculateFine();
    v2->linkToVehicle(1, 1001);
    Violation* v3 = new Violation(3, "UNK-999", DateUtils::addDays(today, -1) + " 11:40:00", noPermit);
    v3->calculateFine();
    v3->markUnregisteredVehicle();
    violations.push_back(v1);
    violations.push_back(v2);
    violations.push_back(v3);

    // Parking areas: Lot A is full (to show the waiting list)
    parkingAreas.push_back(new ParkingArea(1, "Lot A - Main Gate", 30, 0));
    parkingAreas.push_back(new ParkingArea(2, "Lot B - Engineering", 50, 12));
    parkingAreas.push_back(new ParkingArea(3, "Lot C - Library", 20, 5));
    for (ParkingArea* area : parkingAreas)
    {
        area->recordHeartbeat();
    }

    // Mona (Staff) is already waiting for Lot A
    waitingListEntries.push_back(new WaitingListEntry(1, 1003, 1,
        DateUtils::addMinutes(DateUtils::now(), -20), 2));

    // Past sensor readings for the occupancy report
    std::string yesterday = DateUtils::addDays(today, -1);
    std::string threeDaysAgo = DateUtils::addDays(today, -3);
    occupancyRecords.push_back(new OccupancyRecord(threeDaysAgo + " 08:30:00", 1, 28, 30));
    occupancyRecords.push_back(new OccupancyRecord(threeDaysAgo + " 08:30:00", 2, 35, 50));
    occupancyRecords.push_back(new OccupancyRecord(yesterday + " 09:00:00", 1, 30, 30));
    occupancyRecords.push_back(new OccupancyRecord(yesterday + " 09:00:00", 2, 41, 50));
    occupancyRecords.push_back(new OccupancyRecord(yesterday + " 09:00:00", 3, 12, 20));

    // Link permits to their vehicles (same as after loading)
    linkObjects();
}

std::vector<User*>& DataStore::getUsers()
{
    return users;
}

std::vector<Vehicle*>& DataStore::getVehicles()
{
    return vehicles;
}

std::vector<Permit*>& DataStore::getPermits()
{
    return permits;
}

std::vector<ViolationType*>& DataStore::getViolationTypes()
{
    return violationTypes;
}

std::vector<Violation*>& DataStore::getViolations()
{
    return violations;
}

std::vector<Appeal*>& DataStore::getAppeals()
{
    return appeals;
}

std::vector<ParkingArea*>& DataStore::getParkingAreas()
{
    return parkingAreas;
}

std::vector<WaitingListEntry*>& DataStore::getWaitingListEntries()
{
    return waitingListEntries;
}

std::vector<Notification*>& DataStore::getNotifications()
{
    return notifications;
}

std::vector<OccupancyRecord*>& DataStore::getOccupancyRecords()
{
    return occupancyRecords;
}

User* DataStore::findUser(int userId) const
{
    for (User* user : users)
    {
        if (user->getUserId() == userId)
        {
            return user;
        }
    }
    return nullptr;
}

Driver* DataStore::findDriver(int userId) const
{
    return dynamic_cast<Driver*>(findUser(userId));
}

Vehicle* DataStore::findVehicle(int vehicleId) const
{
    for (Vehicle* vehicle : vehicles)
    {
        if (vehicle->getVehicleId() == vehicleId)
        {
            return vehicle;
        }
    }
    return nullptr;
}

Vehicle* DataStore::findVehicleByPlate(std::string plateNumber) const
{
    for (Vehicle* vehicle : vehicles)
    {
        if (vehicle->getPlateNumber() == plateNumber)
        {
            return vehicle;
        }
    }
    return nullptr;
}

Permit* DataStore::findPermit(int permitId) const
{
    for (Permit* permit : permits)
    {
        if (permit->getPermitId() == permitId)
        {
            return permit;
        }
    }
    return nullptr;
}

ViolationType* DataStore::findViolationType(int typeId) const
{
    for (ViolationType* type : violationTypes)
    {
        if (type->getTypeId() == typeId)
        {
            return type;
        }
    }
    return nullptr;
}

Violation* DataStore::findViolation(int violationId) const
{
    for (Violation* violation : violations)
    {
        if (violation->getViolationId() == violationId)
        {
            return violation;
        }
    }
    return nullptr;
}

Appeal* DataStore::findAppeal(int appealId) const
{
    for (Appeal* appeal : appeals)
    {
        if (appeal->getAppealId() == appealId)
        {
            return appeal;
        }
    }
    return nullptr;
}

Appeal* DataStore::findAppealForViolation(int violationId) const
{
    for (Appeal* appeal : appeals)
    {
        if (appeal->getViolationId() == violationId)
        {
            return appeal;
        }
    }
    return nullptr;
}

ParkingArea* DataStore::findArea(int areaId) const
{
    for (ParkingArea* area : parkingAreas)
    {
        if (area->getAreaId() == areaId)
        {
            return area;
        }
    }
    return nullptr;
}
