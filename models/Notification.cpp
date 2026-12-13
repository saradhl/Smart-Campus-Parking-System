#include "Notification.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"

int Notification::nextId = 1;

Notification::Notification(int notificationId,
    int recipientId,
    std::string type,
    std::string content)
{
    this->notificationId = notificationId;
    this->recipientId = recipientId;
    this->type = type;
    this->content = content;
    this->createdAt = "";
    this->isRead = false;
    registerId(notificationId);
}

void Notification::send()
{
    createdAt = DateUtils::now();
    isRead = false;
}

void Notification::markAsRead()
{
    isRead = true;
}

int Notification::getNotificationId() const
{
    return notificationId;
}

std::string Notification::getContent() const
{
    return content;
}

std::string Notification::getCreatedAt() const
{
    return createdAt;
}

std::string Notification::getType() const
{
    return type;
}

bool Notification::getIsRead() const
{
    return isRead;
}

int Notification::getRecipientId() const
{
    return recipientId;
}

// notificationId,recipientId,type,content,createdAt,isRead
std::string Notification::toCSV() const
{
    return CsvUtils::join({ CsvUtils::fromInt(notificationId), CsvUtils::fromInt(recipientId),
        type, content, createdAt, CsvUtils::fromBool(isRead) });
}

Notification* Notification::fromCSV(const std::vector<std::string>& fields)
{
    if (fields.size() < 6)
    {
        return nullptr;
    }
    Notification* notification = new Notification(CsvUtils::toInt(fields[0]), CsvUtils::toInt(fields[1]),
        fields[2], fields[3]);
    notification->createdAt = fields[4];
    notification->isRead = CsvUtils::toBool(fields[5]);
    return notification;
}

int Notification::generateId()
{
    return nextId++;
}

void Notification::registerId(int usedId)
{
    if (usedId >= nextId)
    {
        nextId = usedId + 1;
    }
}
