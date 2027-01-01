#include "GameObject.h"
#include "ObjectManager.h"
//#include <glm/glm.hpp>


GameObject::GameObject()
    {
        ID = OM.amountOfObjects;
        OM.addObject(*this);
    }

GameObject::GameObject(int _xpos, int _ypos, int _width, int _height ) 
    : xpos(_xpos), ypos(_ypos), width(_width), height(_height)
    {
        ID = OM.amountOfObjects;
        OM.addObject(*this);
    }
GameObject::~GameObject()
    {
        OM.deleteObject(*this);
    }
void GameObject::update(){
    return;
}