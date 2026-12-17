#include "MoveRightCommand.h"

// Constructor
MoveRightCommand::MoveRightCommand(Player* player)
    : player(player) {}

// Execute method
void MoveRightCommand::execute() {
    player->move(1.f, 0.f); // Move the player to the right
}
