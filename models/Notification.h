#pragma once
#include <string>
#include <vector>

// FR-15: an in-app notification (no SMS or email). User 1 -- 0..* Notification ("receives")
class Notification {
private:
    int notificationId;
    std::string content;
    std::string createdAt;     // "YYYY-MM-DD HH:MM:SS"
    std::string type;          // "Permit", "Violation", "Appeal", "Offer", "Reminder"
    bool isRead;
    int recipientId;           // userId of the receiver

    static int nextId;

public:
    Notification(int notificationId,
        int recipientId,
        std::string type,
        std::string content);

    // Delivers the notification in the app (stamps the delivery time)
    void send();
    void markAsRead();

    int getNotificationId() const;
    std::string getContent() const;
    std::string getCreatedAt() const;
    std::string getType() const;
    bool getIsRead() const;
    int getRecipientId() const;

    std::string toCSV() const;
    static Notification* fromCSV(const std::vector<std::string>& fields);

    static int generateId();
    static void registerId(int usedId);
};
