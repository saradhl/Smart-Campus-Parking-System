#pragma once
#include <string>
#include <vector>
#include "../models/User.h"
#include "../controllers/AppContext.h"
#include "PermitView.h"
#include "ParkingView.h"
#include "ViolationView.h"
#include "SimulationView.h"

// One option in a role menu: the function name used by hasAccess() + the text shown
struct MenuOption {
    std::string function;
    std::string label;
};

// View (MVC): the start screen and the role menus.
// After sign-in, the user sees only the options their role has access to (FR-01).
class MainMenu {
private:
    AppContext* app;
    std::string dataFolder;
    std::vector<MenuOption> options;
    PermitView permitView;
    ParkingView parkingView;
    ViolationView violationView;
    SimulationView simulationView;

    void showSignIn();
    void showRoleMenu(User* user);
    void runOption(User* user, std::string function);

    void showNotifications(User* user);     // FR-15
    void showReportScreen(User* user);      // FR-16
    void showAssignRoleScreen(User* user);  // FR-01
    void save();

public:
    MainMenu(AppContext* app, std::string dataFolder);
    void show();
};
