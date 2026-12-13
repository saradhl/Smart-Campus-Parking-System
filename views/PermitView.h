#pragma once
#include <string>
#include <vector>
#include "../controllers/AppContext.h"

class User;
class Driver;
class Vehicle;

// Screens for vehicles and permits (FR-02, FR-03, FR-04, FR-06)
class PermitView {
private:
    AppContext* app;

    void registerVehicle(Driver* driver);
    void updateVehicle(Driver* driver);
    void applyForPermit(Driver* driver);
    void renewPermit(Driver* driver);
    void reviewApplications(User* user);
    void issueVisitorPermit(User* user);
    void checkPermitStatus(User* user);

    Vehicle* chooseVehicle(Driver* driver);
    bool chooseSemester(Semester& semester);

public:
    PermitView(AppContext* app);
    // Returns true if this view has a screen for the function
    bool handle(User* user, std::string function);
};
