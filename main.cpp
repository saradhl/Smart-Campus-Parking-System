#include "storage/DataStore.h"
#include "services/IdentityService.h"
#include "models/User.h"
#include "models/WaitingListManager.h"
#include "controllers/AppContext.h"
#include "views/MainMenu.h"

int main()
{
    const std::string dataFolder = "data";

    // Data Management: load the CSV files, or create sample data on the first run
    DataStore store;
    if (!store.load(dataFolder))
    {
        store.seedSampleData();
        store.save(dataFolder);
    }

    // Simulated University Identity System (external): it holds the passwords, not our system.
    // Every demo account uses the password 1234.
    IdentityService identityService;
    for (User* user : store.getUsers())
    {
        identityService.addAccount(user->getUserId(), "1234");
    }

    // Controllers (MVC)
    NotificationController notifications(&store);
    AuthController auth(&identityService, &store.getUsers());
    VehicleController vehicles(&store);
    PermitController permits(&store, &notifications);
    GateController gate(&store);
    ParkingAreaController parkingAreas(&store);
    WaitingListManager waitingList(&store.getWaitingListEntries(), &store.getParkingAreas(), &store.getNotifications());
    ViolationController violations(&store, &notifications);
    AppealController appeals(&store, &notifications);
    ReportController reports(&store);

    // Every parking area reports to the waiting list after a sensor update (FR-14)
    parkingAreas.connectWaitingList(&waitingList);
    // Simulation: the sensors are online when the system starts
    parkingAreas.receiveHeartbeatForAll();

    AppContext app{ &store, &identityService, &auth, &notifications, &vehicles, &permits, &gate,
        &parkingAreas, &waitingList, &violations, &appeals, &reports };

    MainMenu menu(&app, dataFolder);
    menu.show();
    return 0;
}
