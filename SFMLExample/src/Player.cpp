#include "Player.h"
/* Initializes the player's 
speed, attack cooldown, health, and alive status.*/

void Player::initVariables()
{
	this->movementSpeed = 2.f;
	this->attackCooldownMax = 10.f;
	this->attackCooldown = this->attackCooldownMax;
	this->health = 3; // Player starts with 3 health points
	this->isAlive = true;
}

//Initializes the player's Texture
void Player::initTexture()
{
	//Load a texture from file
	if (!this->texture.loadFromFile("Texture/ship.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::could not load texture file." << "\n";
	}

}


// Initializes the player's sprite
void Player::initSprite()
{
	//Set texture  to the sprite
	this->sprite.setTexture(this->texture);

	//resize the sprite
	/*
	// height of window
	float windowHeight = 600.0f; 
	float windowWidth = 800.0f; 

	sf::FloatRect spriteBounds = this->sprite.getLocalBounds();
	this->sprite.setPosition(
		(windowWidth - spriteBounds.width) / 2, 
		windowHeight - spriteBounds.height 
	);
  */
 // Initial position (centered at the bottom of the window)
sf::FloatRect spriteBounds = this->sprite.getLocalBounds();
this->sprite.setOrigin(spriteBounds.width / 2, spriteBounds.height / 2); // Set origin to center
this->sprite.setPosition(
	800.f / 2.f,
	600.f - (spriteBounds.height / 2.f) // Center horizontally, adjusted for sprite's height
);
}

// Constructor
Player::Player()
	: movementSpeed(2.f), attackCooldownMax(10.f), attackCooldown(attackCooldownMax), health(3), isAlive(true), powerUpActive(false)
{
	this->initVariables();
	this->initTexture();
	this->initSprite();
}

// Destructor
Player::~Player()
{
}

//current position of the player's sprite
const sf::Vector2f& Player::getPos() const
{
	return this->sprite.getPosition();
}

// Moves the player's sprite
void Player::move(const float dirX, const float dirY)
{
	this->sprite.move(
		this->movementSpeed * dirX,
		this->movementSpeed * dirY
	);

	sf::FloatRect bounds = this->sprite.getGlobalBounds();

	// Stop at the left edge
	if (bounds.left < 0.f)
	{
		this->sprite.setPosition(
			bounds.width / 2.f,
			this->sprite.getPosition().y
		);
	}

	// Stop at the right edge
	else if (bounds.left + bounds.width > 800.f)
	{
		this->sprite.setPosition(
			800.f - bounds.width / 2.f,
			this->sprite.getPosition().y
		);
	}
}

// Sets the player's position
void Player::setPosition(const sf::Vector2f pos)
{
	this->sprite.setPosition(pos);
}
void Player::setPosition(const float x, const float y)
{
	this->sprite.setPosition(x, y);
}

float Player::getAttackCooldown() const
{
    return this->attackCooldown;
}
// Returns whether the player is still alive.
bool Player::getAliveStatus() const
{
	return this->isAlive;
}

//health
int Player::getHealth() const
{
	return this->health;
}
void Player::addHealth() {
	this->health++;
}

//Player's Position
sf::Vector2f Player::getPosition() const {
	return this->sprite.getPosition(); // Assuming you have a sprite member variable
}

// Checks if the player can attack
const bool Player::canAttack()
{
	if (this->attackCooldown >= this->attackCooldownMax)
	{
		this->attackCooldown = 0.f;

		return true;
	}
	return false;
}

//global bounds of the player's sprite
const sf::FloatRect Player::getBounds() const
{
	return this->sprite.getGlobalBounds();
}


// Updates the Player's attack
void Player::updateAttack()
{
	if (this->attackCooldown < this->attackCooldownMax)
		this->attackCooldown += 0.5f;
}

//Functions
void Player::update()
{
	this->updateAttack();

	// Deactivate power-up when time runs out
	if (this->powerUpActive) {
		if (this->powerUpClock.getElapsedTime().asSeconds() >= this->powerUpDuration) {
			this->powerUpActive = false;  // Deactivate power-up
		}
	}


	// Check if the player is dead
	if (this->health <= 0)
	{
		this->isAlive = false;
		// Optionally hide the player or perform other actions
		this->sprite.setColor(sf::Color::Transparent); // Make player invisible
	}

}
// Method to check if the power-up is active
bool Player::isPowerUpActive() const {
	return this->powerUpActive;
}

// Method to set the power-up status
void Player::setPowerUpActive(bool active) {
	this->powerUpActive = active;

	if (active) {
		this->powerUpClock.restart();  // Reset the clock when power-up is activated
		this->powerUpDuration = 6.f;  // Set power-up duration (e.g., 10 seconds)
	}

}


// Reduces the player's health by one
void Player::takeDamage()
{
	if (this->isAlive)
	{
		--this->health;
		if (this->health <= 0)
		{
			this->isAlive = false;
			// Optionally hide the player or perform other actions
			this->sprite.setColor(sf::Color::Transparent); // Make player invisible
		}
	}
}

// Renders the player's sprite
void Player::render(sf::RenderTarget& target)
{
	if (this->isAlive)
	{
		target.draw(this->sprite);
	}
}

void Player::reset()
{
	this->initVariables();

	// Restore the spaceship's starting position
	sf::FloatRect spriteBounds = this->sprite.getLocalBounds();

	this->sprite.setPosition(
		800.f / 2.f,
		600.f - (spriteBounds.height / 2.f)
	);

	// Make the spaceship visible again
	this->sprite.setColor(sf::Color::White);

	// Disable any active power-up
	this->powerUpActive = false;
	this->powerUpClock.restart();
}