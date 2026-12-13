#pragma once
#include <string>
#include "../controllers/AppContext.h"

class User;
class Driver;
class ViolationType;

// Screens for fines, violations and appeals (FR-07 to FR-11)
class ViolationView {
private:
    AppContext* app;

    void createType(User* user);
    void updateType(User* user);
    void recordViolation(User* user);
    void myViolations(Driver* driver);
    void submitAppeal(Driver* driver);
    void myAppeals(Driver* driver);
    void reviewAppeals(User* user);

    ViolationType* chooseType();

public:
    ViolationView(AppContext* app);
    bool handle(User* user, std::string function);
};
