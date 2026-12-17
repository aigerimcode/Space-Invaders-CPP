#pragma once

#include "Command.h"
#include "Player.h"

// MoveLeftCommand class inheriting from Command
class MoveLeftCommand : public Command {
public:
    // Constructor that takes a Player object
    MoveLeftCommand(Player* player);

    // Overriding execute method to move the player left
    void execute() override;

private:
    Player* player;
};

