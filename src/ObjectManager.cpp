#include "ObjectManager.h"


void ObjectManager::draw(){
    for (auto& obj : objects) obj.draw();
}
void ObjectManager::addObject(GameObject& obj){
    objects.push_back(obj); 
}
void createObject(std::string name, std::string type, float posx, float posy, float sizex, float sizey){
    return;
}