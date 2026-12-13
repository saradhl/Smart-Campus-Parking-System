#pragma once
#include <string>
#include <vector>

// FR-09: a violation type and its fine amount, configured by the Parking Administrator
class ViolationType {
private:
    int typeId;
    std::string name;
    std::string description;
    double amount;              // fine in EGP

    static int nextId;

public:
    ViolationType(int typeId,
        std::string name,
        std::string description,
        double amount);

    // FR-09: the new amount is used for violations recorded AFTER the change
    void updateAmount(double newAmount);

    int getTypeId() const;
    std::string getName() const;
    std::string getDescription() const;
    double getAmount() const;

    std::string toCSV() const;
    static ViolationType* fromCSV(const std::vector<std::string>& fields);

    static int generateId();
    static void registerId(int usedId);
};
