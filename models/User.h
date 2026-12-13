#pragma once
#include <string>
#include <vector>

// Base class for everyone who uses the system (FR-01).
// User is abstract: every account must be one of the role classes
// (Driver, ParkingAdministrator, SecurityOfficer, AppealOfficer,
//  ITAdministrator, UniversityManagement).
class User {
private:
    int userId;
    std::string name;
    std::string role;

public:
    User(int userId,
        std::string name,
        std::string role);
    virtual ~User();

    // FR-01: the password itself is checked by the University Identity System
    // (see services/IdentityService). This method marks the sign-in on our side.
    bool login();

    // FR-01: access to functions is restricted to the user's role.
    // Pure virtual (= 0): each role class writes its own version (polymorphism).
    virtual bool hasAccess(std::string function) const = 0;

    // FR-16: only roles that have access can view reports.
    // Dates use the team format "YYYY-MM-DD".
    std::string viewReport(std::string type,
        std::string startDate,
        std::string endDate) const;

    int getUserId() const;
    std::string getName() const;
    std::string getRole() const;

    // Used by ITAdministrator::assignRole (FR-01)
    void setRole(std::string role);

    // Data storage (CSV): userId,role,name + the fields of each role class
    virtual std::string toCSV() const;
};
