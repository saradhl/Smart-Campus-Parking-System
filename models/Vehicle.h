#pragma once
#include <string>
#include <vector>
class Permit;

// FR-02: a vehicle registered by a driver (up to two per driver).
// A visitor's vehicle (UC-04) has ownerId = 0 because visitors have no account.
class Vehicle {
private:
    int vehicleId;
    int ownerId;                     // userId of the Driver who owns it (0 = visitor)
    std::string plateNumber;
    std::string make;
    std::string model;
    std::string color;
    std::vector<Permit*> permits;    // Vehicle 1 -- 0..* Permit ("has")

    static int nextId;

public:
    Vehicle(int vehicleId,
        std::string plateNumber,
        std::string make,
        std::string model,
        std::string color,
        int ownerId = 0);

    void updateDetails(std::string make,
        std::string model,
        std::string color);

    // FR-06: the permit that lets this vehicle in today (nullptr if none)
    Permit* getActivePermit();
    void addPermit(Permit* permit);

    int getVehicleId() const;
    int getOwnerId() const;
    std::string getPlateNumber() const;
    std::string getMake() const;
    std::string getModel() const;
    std::string getColor() const;
    std::vector<Permit*> getPermits() const;

    // Data storage (CSV). Permits are linked again by DataStore using Permit's vehicleId.
    std::string toCSV() const;
    static Vehicle* fromCSV(const std::vector<std::string>& fields);

    // New IDs
    static int generateId();
    static void registerId(int usedId);
};
