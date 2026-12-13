#pragma once
#include <string>
#include <map>

// Stand-in (stub) for the external University Identity System (FR-01).
// Our system does NOT store passwords: the real identity system holds them.
// This class only simulates that external system so the console app can run.
class IdentityService {
private:
    std::map<int, std::string> accounts;   // userId -> password (held by the external system)
    bool available;                        // false = the identity system is down

public:
    IdentityService();

    // FR-01: returns true when the university identity system accepts the credentials
    bool verify(int userId, std::string password) const;

    // NFR-AVL-01: when the identity system is down, sign-in is temporarily unavailable
    bool isAvailable() const;
    void setAvailable(bool available);

    // Simulation only: add an account to the fake external system
    void addAccount(int userId, std::string password);
};
