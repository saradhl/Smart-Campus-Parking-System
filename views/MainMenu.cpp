#include "MainMenu.h"
#include "Input.h"
#include "../models/Notification.h"
#include "../utils/DateUtils.h"
#include <iostream>

MainMenu::MainMenu(AppContext* app, std::string dataFolder)
    : permitView(app), parkingView(app), violationView(app), simulationView(app, dataFolder)
{
    this->app = app;
    this->dataFolder = dataFolder;

    // Every function in the system. A user only sees the ones where hasAccess() is true.
    options = {
        { "registerVehicle",         "Register a vehicle" },                    // FR-02
        { "updateVehicle",           "My vehicles (update details)" },          // FR-02
        { "submitPermitApplication", "Apply for a parking permit" },            // FR-03
        { "renewPermit",             "My permits (renew a permit)" },           // FR-03
        { "approvePermit",           "Review permit applications" },            // FR-04
        { "issueVisitorPermit",      "Issue a visitor permit" },                // FR-03
        { "checkPermitStatus",       "Check a vehicle's permit status" },       // FR-06
        { "viewParkingAvailability", "View parking availability" },             // FR-05
        { "joinWaitingList",         "Join a waiting list" },                   // FR-12
        { "confirmAcceptance",       "My waiting list (accept an offer)" },     // FR-14
        { "recordViolation",         "Record a violation" },                    // FR-07
        { "createViolationType",     "Add a violation type" },                  // FR-09
        { "updateViolationType",     "Change a fine amount" },                  // FR-09
        { "viewViolations",          "My violations and fines" },               // FR-08
        { "submitAppeal",            "Appeal a violation" },                    // FR-10
        { "viewAppealStatus",        "My appeals" },                            // FR-10
        { "acceptAppeal",            "Review appeals" },                        // FR-11
        { "viewNotifications",       "My notifications" },                      // FR-15
        { "viewReport",              "View reports" },                          // FR-16
        { "assignRole",              "Assign a role to a user" }                // FR-01
    };
}

void MainMenu::show()
{
    while (true)
    {
        app->runScheduledChecks();
        std::cout << "\n========================================\n";
        std::cout << "   Smart Campus Parking & Permit System\n";
        std::cout << "========================================\n";
        std::cout << "1. Sign in\n";
        std::cout << "2. Test external systems (sensors, gate, identity system, clock)\n";
        std::cout << "0. Exit\n";

        int choice = Input::readChoice("Choose: ", 0, 2);
        if (choice == 0)
        {
            save();
            std::cout << "Goodbye.\n";
            return;
        }
        if (choice == 1)
        {
            showSignIn();
        }
        else
        {
            simulationView.show();
        }
    }
}

// FR-01 / AT-01A / AT-01B / NFR-AVL-01
void MainMenu::showSignIn()
{
    if (!app->auth->isSignInAvailable())
    {
        std::cout << "Sign-in is temporarily unavailable. Please try again later.\n";
        return;
    }

    int userId = Input::readInt("University ID: ");
    std::string password = Input::readLine("Password: ");

    User* user = app->auth->login(userId, password);
    if (user == nullptr)
    {
        std::cout << "Invalid university ID or password.\n";
        return;
    }

    std::cout << "Welcome, " << user->getName() << " (" << user->getRole() << ").\n";
    showRoleMenu(user);
}

// FR-01: only the functions allowed for the user's role are shown
void MainMenu::showRoleMenu(User* user)
{
    while (true)
    {
        app->runScheduledChecks();

        std::vector<MenuOption> allowed;
        for (const MenuOption& option : options)
        {
            if (app->auth->canAccess(user, option.function))
            {
                allowed.push_back(option);
            }
        }

        Input::title(user->getRole() + " menu - " + user->getName());
        int unread = app->notifications->countUnread(user->getUserId());
        if (unread > 0 && user->hasAccess("viewNotifications"))
        {
            std::cout << "You have " << unread << " new notification(s).\n";
        }
        for (size_t i = 0; i < allowed.size(); i++)
        {
            std::cout << (i + 1) << ". " << allowed[i].label << "\n";
        }
        std::cout << "0. Sign out\n";

        int choice = Input::readChoice("Choose: ", 0, (int)allowed.size());
        if (choice == 0)
        {
            std::cout << "Signed out.\n";
            return;
        }
        runOption(user, allowed[choice - 1].function);
        save();
        // assignRole may rebuild the account object of ANOTHER user, never this one,
        // so the "user" pointer is still valid here.
    }
}

void MainMenu::runOption(User* user, std::string function)
{
    // Double-check access even though the menu already hides the option (FR-01)
    if (!app->auth->canAccess(user, function))
    {
        std::cout << "Access denied.\n";
        return;
    }

    if (function == "viewNotifications")
    {
        showNotifications(user);
    }
    else if (function == "viewReport")
    {
        showReportScreen(user);
    }
    else if (function == "assignRole")
    {
        showAssignRoleScreen(user);
    }
    else if (!permitView.handle(user, function)
        && !parkingView.handle(user, function)
        && !violationView.handle(user, function))
    {
        std::cout << "This screen is not available.\n";
    }
}

// FR-15
void MainMenu::showNotifications(User* user)
{
    Input::title("My notifications");
    std::vector<Notification*> list = app->notifications->getNotificationsFor(user->getUserId());
    if (list.empty())
    {
        std::cout << "You have no notifications.\n";
        return;
    }
    for (Notification* notification : list)
    {
        std::cout << (notification->getIsRead() ? "  " : "* ") << notification->getCreatedAt() << " ["
            << notification->getType() << "] " << notification->getContent() << "\n";
    }
    app->notifications->markAllAsRead(user->getUserId());
}

// FR-16 / AT-16A
void MainMenu::showReportScreen(User* user)
{
    Input::title("Reports");
    std::cout << "1. Permit counts\n2. Parking occupancy\n3. Recorded violations\n4. All of them\n0. Back\n";
    int type = Input::readChoice("Report: ", 0, 4);
    if (type == 0)
    {
        return;
    }
    std::string types[] = { "Permits", "Occupancy", "Violations", "All" };
    std::string startDate = Input::readDate("Start date (YYYY-MM-DD): ");
    std::string endDate = Input::readDate("End date (YYYY-MM-DD): ");
    std::cout << app->reports->generateReport(user, types[type - 1], startDate, endDate) << "\n";
}

// FR-01: IT Administrator assigns a role
void MainMenu::showAssignRoleScreen(User* user)
{
    Input::title("Assign a role");
    int targetId = Input::readInt("User's university ID: ");
    User* target = app->auth->findUser(targetId);
    if (target == nullptr)
    {
        std::cout << "No user with this ID.\n";
        return;
    }
    if (target == user)
    {
        std::cout << "You cannot change your own role.\n";
        return;
    }
    std::cout << "Current role of " << target->getName() << ": " << target->getRole() << "\n";

    std::string roles[] = { "Student", "Faculty", "Staff", "ParkingAdministrator",
        "SecurityOfficer", "AppealOfficer", "ITAdministrator", "UniversityManagement" };
    for (int i = 0; i < 8; i++)
    {
        std::cout << (i + 1) << ". " << roles[i] << "\n";
    }
    int choice = Input::readChoice("New role (0 = back): ", 0, 8);
    if (choice == 0)
    {
        return;
    }

    if (app->auth->assignRole(user, targetId, roles[choice - 1]))
    {
        std::cout << "[OK] Role updated to " << roles[choice - 1] << ".\n";
    }
    else
    {
        std::cout << "[!] The role was not changed.\n";
    }
}

void MainMenu::save()
{
    if (!app->store->save(dataFolder))
    {
        std::cout << "[!] Could not save the data to the " << dataFolder << " folder.\n";
    }
}
