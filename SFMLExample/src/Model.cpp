#include "Model.h"
#include "UFO.h"


// Constructor
Model::Model(Player* player, std::vector<Bullet*>& bullets, std::map<std::string, sf::Texture*>& textures, UFO* ufo, sf::RenderWindow* window)
    : player(player), bullets(bullets), textures(textures), window(window), ufo(ufo)  {

}

// Method to update the UFO
void Model::updateUFO() {
    if (this->ufo) {
        this->ufo->update(); // Update UFO position and check for shooting

        if (this->ufo->canShoot()) {
            // Create a new bullet for the UFO
            Bullet* ufoBullet = new Bullet(
                this->textures["UFO_BULLET"],
                this->ufo->getPosition().x + this->ufo->getBounds().width / 2.f,
                this->ufo->getPosition().y + this->ufo->getBounds().height,
                0.f, 1.f, 5.f, BulletType::UFO
            );
            this->bullets.push_back(ufoBullet);

            // Restart the shoot timer for the UFO
            this->ufo->resetShootTimer();
        }
        // Drop a heart every second UFO destruction
        // Drop a heart every second UFO destruction
        if (this->ufo->isAlive())
        {
            this->ufoDeathHandled = false;
        }
        else if (!this->ufoDeathHandled)
        {
            this->ufoKillCount++;

            if (this->ufoKillCount % 2 == 0)
            {
                Bullet* powerUpBullet = new Bullet(
                    this->textures["POWER_UP"],
                    this->ufo->getPosition().x + this->ufo->getBounds().width / 2.f,
                    this->ufo->getPosition().y + this->ufo->getBounds().height,
                    0.f, 1.f, 1.f, BulletType::POWER_UP
                );

                powerUpBullet->setScale(0.8f, 0.8f);
                this->bullets.push_back(powerUpBullet);
            }

            this->ufoDeathHandled = true;
        }

	}

}

void Model::setUFO(UFO* ufo)
{
    this->ufo = ufo;
    this->ufoDeathHandled = false;
}

// Method to update bullets
void Model::updateBullets() {
    unsigned counter = 0;
    for (auto* bullet : this->bullets) {
        bullet->update();

        // Check if the bullet is off the top or bottom of the screen
        if (bullet->getBounds().top + bullet->getBounds().height < 0.f ||
            bullet->getBounds().top > this->window->getSize().y) {
            // Delete the bullet
            delete this->bullets.at(counter);
            this->bullets.erase(this->bullets.begin() + counter);
        }
        else {
            ++counter; // Only increment if no bullet is removed
        }
    }
}


