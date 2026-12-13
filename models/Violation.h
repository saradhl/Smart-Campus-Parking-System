#pragma once
#include <string>
#include <vector>

class ViolationType;

// FR-07 / FR-08 / FR-10: a parking violation recorded by a Security Officer.
// Status follows the Parking Violation state diagram:
//   "Registered"  (plate belongs to a user)   -> "Appeal review" or "Appeal window closed"
//   "Unregistered" (plate not in the registry, no linked account)
//   "Appeal review" -> "Appeal accepted" (fine cancelled) or "Appeal rejected" (fine stays)
class Violation {
private:
    int violationId;
    std::string plateNumber;
    std::string dateTime;          // "YYYY-MM-DD HH:MM:SS"
    double fineAmount;             // EGP, fixed when the violation is recorded (FR-09)
    std::string status;
    ViolationType* type;           // ViolationType 1 -- 0..* Violation ("classifies")
    int typeId;
    int vehicleId;                 // 0 = unregistered vehicle
    int ownerId;                   // userId of the linked account, 0 = none

    static int nextId;

public:
    Violation(int violationId,
        std::string plateNumber,
        std::string dateTime,
        ViolationType* type);

    // FR-08: fine = the amount configured for the type at recording time
    double calculateFine();
    void cancelFine();                 // appeal accepted (FR-11)
    bool isAppealAvailable() const;    // FR-10 / NFR-BUS-01: within 7 calendar days
    void markUnregisteredVehicle();    // FR-07
    void appealWindowExpires();        // more than 7 days and no appeal
    void keepFineActive();             // appeal rejected (FR-11)

    // Added in the refined design
    void linkToVehicle(int vehicleId, int ownerId);   // FR-07: link to the owner's account
    void startAppealReview();                         // state: Registered -> Appeal review
    bool isFineActive() const;

    int getViolationId() const;
    std::string getPlateNumber() const;
    std::string getDateTime() const;
    std::string getDate() const;
    double getFineAmount() const;
    std::string getStatus() const;
    ViolationType* getType() const;
    int getTypeId() const;
    int getVehicleId() const;
    int getOwnerId() const;
    void setType(ViolationType* type);   // used by DataStore when loading

    std::string toCSV() const;
    static Violation* fromCSV(const std::vector<std::string>& fields);

    static int generateId();
    static void registerId(int usedId);
};
