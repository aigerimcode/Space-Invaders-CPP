#include "ShootCommand.h"

// Constructor
ShootCommand::ShootCommand(Player* player, std::vector<Bullet*>& bullets,
    std::map<std::string, sf::Texture*>& textures, sf::Sound& shootSound)
    : player(player), bullets(bullets), textures(textures), shootSound(shootSound) {}

// Execute method
void ShootCommand::execute() {
    if (player->canAttack()) {
        if (player->isPowerUpActive()) {
            // Create three bullets when power-up is active
            bullets.push_back(new Bullet(
                textures["BULLET"],
                player->getPos().x,
                player->getPos().y,
                -0.5f, -1.f, 5.f,  // Left bullet
                BulletType::PLAYER));

            bullets.push_back(new Bullet(
                textures["BULLET"],
                player->getPos().x,
                player->getPos().y,
                0.f, -1.f, 5.f,   // Center bullet
                BulletType::PLAYER));

            bullets.push_back(new Bullet(
                textures["BULLET"],
                player->getPos().x,
                player->getPos().y,
                0.5f, -1.f, 5.f,  // Right bullet
                BulletType::PLAYER));
        }
        else {
            // Create a single bullet
            bullets.push_back(new Bullet(
                textures["BULLET"],
                player->getPos().x,
                player->getPos().y,
                0.f, -1.f, 5.f,
                BulletType::PLAYER));
        }
        // Play shooting sound
        shootSound.play();
    }
}
