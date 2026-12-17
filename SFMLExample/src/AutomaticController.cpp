#include "AutomaticController.h"

//Constructor
AutomaticController::AutomaticController(Player* player, std::vector<Bullet*>& bullets,
    std::map<std::string, sf::Texture*>& textures)
    : player(player), bullets(bullets), textures(textures) {
   
}

//Update method to be called in the game loop
void AutomaticController::update() {
    moveAutomatically();
    shootAutomatically();
}

//Automatic movement logic
void AutomaticController::moveAutomatically() {
    // Move the player left and right automatically in a pattern or based on certain conditions
    if (movementClock.getElapsedTime().asSeconds() > 1.f) {
     // Random left or right
        float direction = rand() % 2 == 0 ? -30.f : 30.f; 
         // Move player
        player->move(direction, 0.f);  
        // Reset clock for next movement
        movementClock.restart();  
    }
}

  // Automatic shooting logic
void AutomaticController::shootAutomatically() {
    // Automatically shoot bullets at regular intervals
    if (shootingClock.getElapsedTime().asSeconds() > 0.f && player->canAttack()) {
        bullets.push_back(new Bullet(
            textures["BULLET"],
            player->getPos().x,
            player->getPos().y,
            0.f, -1.f, 5.f,  // Move bullet upward
            BulletType::PLAYER));

      //  shootSound.play();  // Play shooting sound
        shootingClock.restart();  // Reset clock for next shooting
    }
}
