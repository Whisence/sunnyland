#include "ObjectManager.h"

ObjectManager OM;

void ObjectManager::addObject(GameObject& obj){
    objects.push_back(&obj);
    amountOfObjects++;
}
void ObjectManager::deleteObject(GameObject& obj){
    objects.erase(objects.begin() + obj.ID);
    changeID(obj.ID);
}
void ObjectManager::changeID(int ID){
    for (auto obj : objects){
        if (obj->ID > ID) obj->ID--;
    }
    amountOfObjects--;
}
void ObjectManager::updateAll(){
    return;
    /*for (auto* obj : objects){ 
        obj->draw();
    }
    for (auto* obj : interface){ 
        if (auto* sym = dynamic_cast<SymbolObject*>(obj)) ;
        else glUseProgram(shaderprogram);
        obj->draw();
    }*/
}