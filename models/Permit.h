#pragma once
#include <string>
#include <vector>

// FR-03 / FR-04 / FR-06: a semester permit (students, faculty, staff)
// or a one-day visitor permit.
// Status follows the Parking Permit state diagram:
//   Pending -> Approved / Rejected,  Approved -> Expired,  Expired -> Pending (renew)
class Permit {
private:
    int permitId;
    std::string permitType;        // "Semester" or "Visitor"
    std::string status;            // "Pending", "Approved", "Rejected", "Expired"
    std::string startDate;         // "YYYY-MM-DD"
    std::string endDate;           // "YYYY-MM-DD"
    std::string rejectionReason;
    int vehicleId;                 // the vehicle this permit is for
    int applicantId;               // the Driver who applied (0 = visitor permit)

    static int nextId;

public:
    Permit(int permitId,
        std::string permitType,
        std::string startDate,
        std::string endDate,
        int vehicleId = 0,
        int applicantId = 0);

    void approveApplication();
    void rejectApplication(std::string reason);
    bool getValidationRequest();
    void revokeGateAccess();
    void renewPermit();
    void updateDates(std::string newStartDate,
        std::string newEndDate);

    int getPermitId() const;
    std::string getPermitType() const;
    std::string getStatus() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    std::string getRejectionReason() const;
    int getVehicleId() const;
    int getApplicantId() const;

    // Data storage (CSV)
    std::string toCSV() const;
    static Permit* fromCSV(const std::vector<std::string>& fields);

    // New IDs
    static int generateId();
    static void registerId(int usedId);
};
