#include "VehicleController.h"
#include "../models/Driver.h"
#include "../models/Vehicle.h"
#include "../utils/CsvUtils.h"
#include <cctype>

VehicleController::VehicleController(DataStore* store)
{
    this->store = store;
}

Result VehicleController::registerVehicle(Driver* driver, std::string plateNumber, std::string make,
    std::string model, std::string color)
{
    plateNumber = normalizePlate(plateNumber);
    make = CsvUtils::trim(make);
    model = CsvUtils::trim(model);
    color = CsvUtils::trim(color);

    if (driver == nullptr)
    {
        return Result::fail("Only drivers can register vehicles.");
    }
    // UC-01 A1
    if (plateNumber.empty() || make.empty() || model.empty() || color.empty())
    {
        return Result::fail("Plate number, make, model and color are all required.");
    }
    if (!isValidPlate(plateNumber))
    {
        return Result::fail("The plate number is not valid. Use 3 to 15 letters and digits, e.g. ABC-123.");
    }
    // UC-01 A2
    if (findByPlate(plateNumber) != nullptr)
    {
        return Result::fail("Plate " + plateNumber + " is already registered to another vehicle.");
    }
    // UC-01 A3
    if ((int)getVehiclesOf(driver).size() >= MAX_VEHICLES)
    {
        return Result::fail("You already have " + std::to_string(MAX_VEHICLES) + " vehicles registered.");
    }

    Vehicle* vehicle = driver->registerVehicle(plateNumber, make, model, color);
    store->getVehicles().push_back(vehicle);
    return Result::ok("Vehicle " + plateNumber + " registered.");
}

Result VehicleController::updateVehicle(Driver* driver, Vehicle* vehicle, std::string make,
    std::string model, std::string color)
{
    make = CsvUtils::trim(make);
    model = CsvUtils::trim(model);
    color = CsvUtils::trim(color);

    if (make.empty() || model.empty() || color.empty())
    {
        return Result::fail("Make, model and color are all required.");
    }
    if (driver == nullptr || !driver->updateVehicle(vehicle, make, model, color))
    {
        return Result::fail("You can only update your own vehicles.");
    }
    return Result::ok("Vehicle " + vehicle->getPlateNumber() + " updated.");
}

std::vector<Vehicle*> VehicleController::getVehiclesOf(Driver* driver) const
{
    std::vector<Vehicle*> result;
    if (driver == nullptr)
    {
        return result;
    }
    for (Vehicle* vehicle : store->getVehicles())
    {
        if (vehicle->getOwnerId() == driver->getUserId())
        {
            result.push_back(vehicle);
        }
    }
    return result;
}

Vehicle* VehicleController::findByPlate(std::string plateNumber) const
{
    return store->findVehicleByPlate(normalizePlate(plateNumber));
}

std::string VehicleController::normalizePlate(std::string plateNumber)
{
    std::string plate = CsvUtils::trim(plateNumber);
    for (char& c : plate)
    {
        c = (char)std::toupper((unsigned char)c);
    }
    return plate;
}

bool VehicleController::isValidPlate(std::string plateNumber)
{
    if (plateNumber.size() < 3 || plateNumber.size() > 15)
    {
        return false;
    }
    bool hasDigit = false;
    for (char c : plateNumber)
    {
        if (std::isdigit((unsigned char)c))
        {
            hasDigit = true;
        }
        else if (!std::isalpha((unsigned char)c) && c != '-' && c != ' ')
        {
            return false;
        }
    }
    return hasDigit;
}
