#include "NotificationController.h"
#include "../models/Notification.h"
#include "../models/User.h"

NotificationController::NotificationController(DataStore* store)
{
    this->store = store;
}

void NotificationController::notify(int userId, std::string type, std::string content)
{
    Notification* notification = new Notification(Notification::generateId(), userId, type, content);
    notification->send();
    store->getNotifications().push_back(notification);
}

void NotificationController::notifyRole(std::string role, std::string type, std::string content)
{
    for (User* user : store->getUsers())
    {
        if (user->getRole() == role)
        {
            notify(user->getUserId(), type, content);
        }
    }
}

std::vector<Notification*> NotificationController::getNotificationsFor(int userId) const
{
    std::vector<Notification*> result;
    std::vector<Notification*>& all = store->getNotifications();
    for (size_t i = all.size(); i > 0; i--)
    {
        if (all[i - 1]->getRecipientId() == userId)
        {
            result.push_back(all[i - 1]);
        }
    }
    return result;
}

int NotificationController::countUnread(int userId) const
{
    int count = 0;
    for (Notification* notification : store->getNotifications())
    {
        if (notification->getRecipientId() == userId && !notification->getIsRead())
        {
            count++;
        }
    }
    return count;
}

void NotificationController::markAllAsRead(int userId)
{
    for (Notification* notification : store->getNotifications())
    {
        if (notification->getRecipientId() == userId)
        {
            notification->markAsRead();
        }
    }
}
