#pragma once
#include <string>

// What a controller returns to a view: did it work, and the message to show.
// Keeps all user messages out of the models and all cout out of the controllers.
struct Result {
    bool success;
    std::string message;

    static Result ok(std::string message)
    {
        return Result{ true, message };
    }

    static Result fail(std::string message)
    {
        return Result{ false, message };
    }
};
