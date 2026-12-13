#include "IdentityService.h"

IdentityService::IdentityService()
{
    this->available = true;
}

bool IdentityService::verify(int userId, std::string password) const
{
    if (!available)
    {
        return false;
    }

    auto it = accounts.find(userId);
    if (it == accounts.end())
    {
        return false;
    }
    return it->second == password;
}

bool IdentityService::isAvailable() const
{
    return available;
}

void IdentityService::setAvailable(bool available)
{
    this->available = available;
}

void IdentityService::addAccount(int userId, std::string password)
{
    accounts[userId] = password;
}
