#ifndef PLAYER
#define PLAYER
#include "GameObject.h"
class Player : public GameObject{
public:

Player();
~Player() = default;
virtual void update(float deltaTime);
virtual void draw();
};
#endif