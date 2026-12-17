#pragma once

// Abstract Command class
class Command {
public:
    virtual ~Command() = default;

    // Virtual function to execute the command
    virtual void execute() = 0;
};
