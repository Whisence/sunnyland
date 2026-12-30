#ifndef OBJECT_MANAGER
#define OBJECT_MANAGER
#include "shaders.h"
#include <string>
#include <vector>
#include "GameObject.h"
#include "TextObject.h"
#include <iostream>

class ObjectManager{
private:
    float pixelX = 1.f;
    float pixelY = 1.f;
public:
    int amountOfObjects = 0;
    std::vector <GameObject*> objects;
    std::vector <GameObject*> interface;
    void addObject(GameObject& obj);
    void addInterface(GameObject& obj);
    void addInterface(TextObject& obj);
    void updateAll();
    
};
extern ObjectManager OM;
#endif