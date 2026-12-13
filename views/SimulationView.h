#pragma once
#include <string>
#include "../controllers/AppContext.h"

// Testing screen for the prototype.
// The parking sensors, the electronic gate and the University Identity System are
// EXTERNAL systems (out of scope, Phase 1). There is no real hardware here, so this
// screen lets the tester type what those systems would send, and calls the same
// functions they would call (e.g. ParkingArea.updateAvailableSpaces through the controller).
// It also moves the clock forward to show the time-based rules.
class SimulationView {
private:
    AppContext* app;
    std::string dataFolder;

    void sensorUpdate();
    void sensorHeartbeat();
    void gateRequest();
    void switchIdentitySystem();

public:
    SimulationView(AppContext* app, std::string dataFolder);
    void show();
};
