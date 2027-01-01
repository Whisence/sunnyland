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
    void addObject(GameObject& obj);
    void deleteObject(GameObject& obj);
    void changeID(int ID);
    void updateAll();
};
extern ObjectManager OM;
#endif