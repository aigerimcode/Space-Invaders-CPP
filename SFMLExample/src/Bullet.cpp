#include "Bullet.h"

Bullet::Bullet()
{

}
      // Constructor
Bullet::Bullet(sf::Texture* texture, float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed, BulletType type)
	: type(type)
	
{
	this->shape.setTexture(*texture);
	this->shape.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;

	//get original size of Sprite
	sf::IntRect textureRect = this->shape.getTextureRect();

	if (this->type == BulletType::POWER_UP || this->type == BulletType::POWER_UP_BULLET) {
		// For power-up bullets, do not adjust texture rect height
		this->shape.setScale(0.4f, 0.5f);
	}
	else {
		// For other bullet types, adjust the texture rect height
		textureRect.height /= 2;
		this->shape.setScale(0.4f, 0.5f); // Adjust scaling as needed
		this->shape.setTextureRect(textureRect);
	}

	this->shape.setTextureRect(textureRect);
}


void Bullet::setTexture(sf::Texture* texture) {
	this->shape.setTexture(*texture);
}

void Bullet::setScale(float scaleX, float scaleY) {
	this->shape.setScale(scaleX, scaleY);
}

BulletType Bullet::getType() const {
	return this->type;
}


Bullet::~Bullet()
{
}

const sf::FloatRect Bullet::getBounds() const
{
	return this->shape.getGlobalBounds();
}

void Bullet::update() {

	//Movement
	this->shape.move(this->movementSpeed * this->direction);

}

//Draw Bullet
void Bullet::render(sf::RenderTarget* target) {

	target->draw(this->shape);
}

