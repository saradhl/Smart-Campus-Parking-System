#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"
#include "../utils/Result.h"

class Driver;
class Vehicle;

// FR-02: register and update vehicles (UC-01)
class VehicleController {
private:
    DataStore* store;

public:
    static const int MAX_VEHICLES = 2;

    VehicleController(DataStore* store);

    // AT-02A / AT-02B: required fields, unique plate, at most two vehicles
    Result registerVehicle(Driver* driver, std::string plateNumber, std::string make,
        std::string model, std::string color);
    Result updateVehicle(Driver* driver, Vehicle* vehicle, std::string make,
        std::string model, std::string color);

    std::vector<Vehicle*> getVehiclesOf(Driver* driver) const;
    Vehicle* findByPlate(std::string plateNumber) const;

    // Plates are saved in capitals without spaces at the ends, e.g. " abc-123 " -> "ABC-123"
    static std::string normalizePlate(std::string plateNumber);
    // 3 to 15 letters, digits, '-' or spaces, with at least one digit (e.g. "ABC-123")
    static bool isValidPlate(std::string plateNumber);
};
