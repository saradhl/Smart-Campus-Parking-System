#include "Vehicle.h"
#include "Permit.h"
#include "../utils/CsvUtils.h"

int Vehicle::nextId = 1;

Vehicle::Vehicle(int vehicleId,
    std::string plateNumber,
    std::string make,
    std::string model,
    std::string color,
    int ownerId)
{
    this->vehicleId = vehicleId;
    this->plateNumber = plateNumber;
    this->make = make;
    this->model = model;
    this->color = color;
    this->ownerId = ownerId;
    registerId(vehicleId);
}
void Vehicle::updateDetails(std::string make,
    std::string model,
    std::string color)
{
    this->make = make;
    this->model = model;
    this->color = color;
}
Permit* Vehicle::getActivePermit()
{
    for (Permit* permit : permits)
    {
        if (permit->getValidationRequest())
        {
            return permit;
        }
    }

    return nullptr;
}
void Vehicle::addPermit(Permit* permit)
{
    if (permit != nullptr)
    {
        permits.push_back(permit);
    }
}

int Vehicle::getVehicleId() const
{
    return vehicleId;
}

int Vehicle::getOwnerId() const
{
    return ownerId;
}

std::string Vehicle::getPlateNumber() const
{
    return plateNumber;
}

std::string Vehicle::getMake() const
{
    return make;
}

std::string Vehicle::getModel() const
{
    return model;
}

std::string Vehicle::getColor() const
{
    return color;
}

std::vector<Permit*> Vehicle::getPermits() const
{
    return permits;
}

// vehicleId,ownerId,plateNumber,make,model,color
std::string Vehicle::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(vehicleId), CsvUtils::fromInt(ownerId),
        plateNumber, make, model, color });
}

Vehicle* Vehicle::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 6)
    {
        return nullptr;
    }
    return new Vehicle(CsvUtils::toInt(fields[0]), fields[2], fields[3], fields[4], fields[5],
        CsvUtils::toInt(fields[1]));
}

int Vehicle::generateId()
{
    return nextId++;
}

void Vehicle::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
