#include "ViolationType.h"
#include "../utils/CsvUtils.h"

int ViolationType::nextId = 1;

ViolationType::ViolationType(int typeId,
    std::string name,
    std::string description,
    double amount)
{
    this->typeId = typeId;
    this->name = name;
    this->description = description;
    this->amount = amount;
    registerId(typeId);
}

void ViolationType::updateAmount(double newAmount)
{
    if (newAmount > 0)
    {
        amount = newAmount;
    }
}

int ViolationType::getTypeId() const
{
    return typeId;
}

std::string ViolationType::getName() const
{
    return name;
}

std::string ViolationType::getDescription() const
{
    return description;
}

double ViolationType::getAmount() const
{
    return amount;
}

// typeId,name,description,amount
std::string ViolationType::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(typeId), name, description, CsvUtils::fromDouble(amount) });
}

ViolationType* ViolationType::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 4)
    {
        return nullptr;
    }
    return new ViolationType(CsvUtils::toInt(fields[0]), fields[1], fields[2], CsvUtils::toDouble(fields[3]));
}

int ViolationType::generateId()
{
    return nextId++;
}

void ViolationType::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
