//#pragma once
#ifndef BULLET_H
#define BULLET_H
#include<SFML/Graphics.hpp>
#include<iostream>

//Bullet types, extra Life and triple Bullet powerup
enum class BulletType {
	PLAYER,
	INVADER,
	UFO,
	POWER_UP,
	POWER_UP_BULLET
};


class Bullet
{
private:
	sf::Sprite shape;
	sf::Vector2f direction;
	float movementSpeed;
	BulletType type;

public:
	Bullet();
	Bullet(sf::Texture* texture, float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed, BulletType type);

	BulletType getType() const;
	virtual ~Bullet();

	//Accessor
	const sf::FloatRect getBounds() const;

	virtual void update();

	virtual void render(sf::RenderTarget* target);

	// Method to set the texture and size
	void setTexture(sf::Texture* texture);

	void setScale(float scaleX, float scaleY);

};

#endif // !BULLET_H

