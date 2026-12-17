#ifndef INVADERBULLET_H
#define INVADERBULLET_H

#include "Bullet.h"

class InvaderBullet : public Bullet {
public:
    InvaderBullet(sf::Texture* texture, float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
    virtual ~InvaderBullet();
};

#endif // INVADERBULLET_H