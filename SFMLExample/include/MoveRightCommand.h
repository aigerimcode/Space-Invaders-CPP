#pragma once

#include "Command.h"
#include "Player.h"

// MoveRightCommand class inheriting from Command
class MoveRightCommand : public Command {
public:
    // Constructor that takes a Player object
    MoveRightCommand(Player* player);

    // Overriding execute method to move the player right
    void execute() override;

private:
    Player* player;
};
