#include "ObjectManager.h"

void ObjectManager::draw(){
    for (auto& obj : objects) obj.draw();
}
void ObjectManager::addObject(GameObject& obj){
    objects.push_back(obj); 
    delete &obj;
}