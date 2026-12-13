#pragma once
#include <string>
#include <vector>

class User;
class Driver;
class Vehicle;
class Permit;
class ViolationType;
class Violation;
class Appeal;
class ParkingArea;
class WaitingListEntry;
class Notification;
class OccupancyRecord;

// Data Management: keeps every object in memory while the program runs
// and saves/loads them as CSV files in the data/ folder.
// Objects point to each other in memory; in the CSV files they are linked by IDs,
// and linkObjects() rebuilds the pointers after loading.
// The DataStore owns all objects and deletes them at the end.
class DataStore {
private:
    std::vector<User*> users;
    std::vector<Vehicle*> vehicles;
    std::vector<Permit*> permits;
    std::vector<ViolationType*> violationTypes;
    std::vector<Violation*> violations;
    std::vector<Appeal*> appeals;
    std::vector<ParkingArea*> parkingAreas;
    std::vector<WaitingListEntry*> waitingListEntries;
    std::vector<Notification*> notifications;
    std::vector<OccupancyRecord*> occupancyRecords;

    User* userFromCSV(const std::vector<std::string>& fields) const;
    void linkObjects();
    void clear();

public:
    DataStore();
    ~DataStore();

    // Returns false when there is no saved data yet (first run)
    bool load(std::string folder);
    bool save(std::string folder) const;
    // First run: sample users, vehicles, permits, parking areas and fines
    void seedSampleData();

    std::vector<User*>& getUsers();
    std::vector<Vehicle*>& getVehicles();
    std::vector<Permit*>& getPermits();
    std::vector<ViolationType*>& getViolationTypes();
    std::vector<Violation*>& getViolations();
    std::vector<Appeal*>& getAppeals();
    std::vector<ParkingArea*>& getParkingAreas();
    std::vector<WaitingListEntry*>& getWaitingListEntries();
    std::vector<Notification*>& getNotifications();
    std::vector<OccupancyRecord*>& getOccupancyRecords();

    User* findUser(int userId) const;
    Driver* findDriver(int userId) const;
    Vehicle* findVehicle(int vehicleId) const;
    Vehicle* findVehicleByPlate(std::string plateNumber) const;
    Permit* findPermit(int permitId) const;
    ViolationType* findViolationType(int typeId) const;
    Violation* findViolation(int violationId) const;
    Appeal* findAppeal(int appealId) const;
    Appeal* findAppealForViolation(int violationId) const;
    ParkingArea* findArea(int areaId) const;
};
