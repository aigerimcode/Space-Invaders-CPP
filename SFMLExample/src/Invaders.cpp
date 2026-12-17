#include "Invaders.h"
#include "Bullet.h"
#include <SFML/System/Clock.hpp>
#include <cstdlib>  // For rand()
#include <cmath>
#include <algorithm> 

// Constants for invader movement speed, screen dimensions, and base size
const float Invaders::ENEMY_MOVE_SPEED = 0.5f;  //was 1.0f
const float Invaders::SCREEN_WIDTH = 800.0f;
const float Invaders::BASE_SIZE = 32.0f;
const float Invaders::SCREEN_HEIGHT = 600.0f;

// Constructor for Invaders class
Invaders::Invaders(InvaderType type) : type(type),  x(0), y(0), speed(0.35f),  direction(1){
	loadTexture(); // Load the appropriate texture based on invader type

	// Set texture rect, origin, and scale of the invader sprite
	sf::Vector2u invaderChar = texture->getSize();
	invaderChar.x /= 1;
	invaderChar.y /= 1;

	invader.setTexture(*texture);
	invader.setTextureRect(sf::IntRect(invaderChar.x * 0, invaderChar.y * 0, invaderChar.x, invaderChar.y));
	invader.setOrigin(invaderChar.x / 2, invaderChar.y / 2);

	invader.setScale(0.2f, 0.2f);

	// Set points based on invader type
	switch (type) {
	case InvaderType::RED:
		points = 10;
		break;
	case InvaderType::YELLOW:
		points = 20;
		break;
	case InvaderType::BLUE:
		points = 30;
		break;
	default:
		points = 40; // Default value if type is not recognized
		break;
	}

	// Set a random shooting interval between 2 to 4 seconds
	shootInterval = sf::seconds(static_cast<float>(rand() % 3 + 2));

}

// Load the appropriate texture based on invader type
void Invaders::loadTexture()
{
	// Shared textures: loaded only once for each invader colour
	static sf::Texture sharedTextures[3][2];
	static bool loaded[3] = { false, false, false };

	int index = static_cast<int>(type);

	if (!loaded[index])
	{
		std::string file1;
		std::string file2;

		if (type == InvaderType::RED)
		{
			file1 = "Texture/red1.jpg";
			file2 = "Texture/red2.jpg";
		}
		else if (type == InvaderType::YELLOW)
		{
			file1 = "Texture/yellow1.jpg";
			file2 = "Texture/yellow2.jpg";
		}
		else if (type == InvaderType::BLUE)
		{
			file1 = "Texture/blue1.jpg";
			file2 = "Texture/blue2.jpg";
		}

		if (!sharedTextures[index][0].loadFromFile(file1))
			std::cerr << "Failed to load: " << file1 << std::endl;

		if (!sharedTextures[index][1].loadFromFile(file2))
			std::cerr << "Failed to load: " << file2 << std::endl;

		loaded[index] = true;
	}

	// Give this invader pointers to the shared textures
	texture = &sharedTextures[index][0];
	texture2 = &sharedTextures[index][1];
}

// Animate invader legs
void Invaders::updateAnimation()
{
	if (animationClock.getElapsedTime().asSeconds() >= 0.2f)
	{
		animationFrame = !animationFrame;

		if (animationFrame)
			invader.setTexture(*texture2);
		else
			invader.setTexture(*texture);

		animationClock.restart();
	}
}

// Check if the invader can shoot based on the elapsed time and a random chance
bool Invaders::canShoot() {
	// Check if enough time has passed since the last shot
	if (shootTimer.getElapsedTime() >= shootInterval) {
		int r = rand() % 1000; // ( Increased the range for less frequent shooting)
		if (r == 500) {  // Random chance to shoot
			return true;
		}
	}
	return false;
}

// Adjust shooting interval based on the current game level
void Invaders::setShootIntervalBasedOnLevel(int level) {
	// Decrease the shooting interval as the level increases
	float minInterval = 1.0f; // Minimum shooting interval (in seconds)
	float maxInterval = 5.0f; // Maximum shooting interval (in seconds)
	float intervalRange = maxInterval - minInterval;

	// Calculate a new interval based on the level, making shooting more frequent
	float interval = maxInterval - (level * intervalRange / 10.0f); 
	if (interval < minInterval) {
		interval = minInterval; 
	}

	shootInterval = sf::seconds(interval);
}
// Accessor for texture (for testing only)
const sf::Texture& Invaders::getTexture() const
{
	return *texture;
}

// Accessor for shooting interval (for testing only)
sf::Time Invaders::getShootingInterval() const {
    return shootInterval;
}

// Update the invader's speed
void Invaders::updateSpeed(float newSpeed) {
	this->speed = newSpeed;
}


// Reset the shooting timer and randomize the next shooting interval
void Invaders::resetShootTimer() {
	shootTimer.restart();
	shootInterval = sf::seconds(static_cast<float>(rand() % 3 + 2));  // Randomize the next interval
}


// Get the points associated with the invader
const int& Invaders::getPoints() const
{
	return this->points;
}

// Render the invader to the window
void Invaders::renderTo(sf::RenderWindow& window)
{
	window.draw(invader);
}

// Set the invader's position
void Invaders::setInvaderPos(sf::Vector2f newPos) {

	invader.setPosition(newPos);
	x = newPos.x;
	y = newPos.y;

}

// Set the invader's speed
void Invaders::setSpeed(float speed) {
	this->speed = speed; // Assuming speed is a member variable
}

// Set the shooting interval
void Invaders::setShootingInterval(sf::Time interval) {
	this->shootInterval = interval; // Assuming shootInterval is a member variable
}

// Move the invader to a new position based on a distance vector
void Invaders::moveTo(sf::Vector2<float> distance)
{
	invader.move(distance);
	x += distance.x;
	y += distance.y;
}

// Move the invader by a specified distance
void Invaders::move(sf::Vector2<float> distance) {
	invader.move(distance);
	x += distance.x;
	y += distance.y;
}

void Invaders::update()
{
	updateAnimation();

	const float SPEED_MULTIPLIER = 1.5f;
	const float DROP_DISTANCE = 32.f;
	const float DROP_SPEED = 1.f;

	// Move horizontally
	if (!movingDown)
	{
		float currentSpeed = (y > SCREEN_HEIGHT / 2.f)
			? speed * SPEED_MULTIPLIER
			: speed;

		if ((direction == 1 && x >= SCREEN_WIDTH - 2 * BASE_SIZE) ||
			(direction == -1 && x <= BASE_SIZE))
		{
			previousDirection = direction;
			movingDown = true;
			dropDistance = 0.f;
		}
		else
		{
			x += currentSpeed * direction;
		}
	}
	else
	{
		// Move down by the same total distance
		float step = std::min(DROP_SPEED, DROP_DISTANCE - dropDistance);

		y += step;
		dropDistance += step;

		// Resume horizontal movement after dropping
		if (dropDistance >= DROP_DISTANCE)
		{
			movingDown = false;
			direction = -previousDirection;
		}
	}

	invader.setPosition(x, y);
}


// Returns the global bound rectangle of the invader sprite.
sf::FloatRect Invaders::getGlobalBounds() const {
	return invader.getGlobalBounds();
}

sf::Vector2f Invaders::getPosition() const {
	return this->invader.getPosition();  // Assuming the invader has a sprite
}

Invaders::~Invaders() {
}

//Accessor
const sf::FloatRect Invaders::getBounds() const
{
	return this->invader.getGlobalBounds();
}
