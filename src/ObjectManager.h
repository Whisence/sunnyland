#ifndef OBJECT_MANAGER
#define OBJECT_MANAGER
#include <string>
#include <vector>
#include "GameObject.h"
#include <iostream>
class ObjectManager{
private:

public:
    void createObject(std::string name, std::string type, float posx, float posy, float sizex, float sizey);
    //функция обновления вершин для всех объектов от изменения размера окна
    //std::vector <GameObject> objects; На будущее надо бы хранить все здесь хз
    std::vector <GameObject*> objects;
    void addObject(GameObject& obj);
    void draw();
    void updateAll(float pixelSizeX, float pixelSizeY);
};
#endif