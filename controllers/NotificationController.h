#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"

class Notification;

// FR-15: in-app notifications only (no SMS or email)
class NotificationController {
private:
    DataStore* store;

public:
    NotificationController(DataStore* store);

    void notify(int userId, std::string type, std::string content);
    // Sends the same notification to every user who has this role (e.g. "AppealOfficer")
    void notifyRole(std::string role, std::string type, std::string content);

    std::vector<Notification*> getNotificationsFor(int userId) const;   // newest first
    int countUnread(int userId) const;
    void markAllAsRead(int userId);
};
