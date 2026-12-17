#include "InvaderBullet.h"

//Constructor
InvaderBullet::InvaderBullet(sf::Texture* texture, float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
    : Bullet(texture, pos_x, pos_y, dir_x, dir_y, movement_speed, BulletType::INVADER)
{
   
}

//Destructor
InvaderBullet::~InvaderBullet()
{
   
}