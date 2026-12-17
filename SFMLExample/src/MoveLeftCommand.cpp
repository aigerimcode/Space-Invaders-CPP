#include "MoveLeftCommand.h"

// Constructor
MoveLeftCommand::MoveLeftCommand(Player* player)
    : player(player) {}

// Execute method
void MoveLeftCommand::execute() {
    player->move(-1.f, 0.f); // Move the player to the left
}
