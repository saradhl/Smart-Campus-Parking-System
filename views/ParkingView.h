#pragma once
#include <string>
#include "../controllers/AppContext.h"

class User;
class Driver;
class ParkingArea;

// Screens for parking availability and the waiting list (FR-05, FR-12, FR-14)
class ParkingView {
private:
    AppContext* app;

    void viewAvailability(User* user);
    void joinWaitingList(Driver* driver, ParkingArea* area);
    void chooseAreaAndJoin(Driver* driver);
    void myWaitingList(Driver* driver);
    void listAreas();

public:
    ParkingView(AppContext* app);
    bool handle(User* user, std::string function);
};
