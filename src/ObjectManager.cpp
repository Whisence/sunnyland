#include "ObjectManager.h"

ObjectManager OM;

void ObjectManager::addObject(GameObject& obj){
    objects.push_back(&obj);
    amountOfObjects++;

}
void ObjectManager::addInterface(GameObject& obj){
    interface.push_back(&obj); 
}
void ObjectManager::addInterface(TextObject& obj){
    for (auto& objs : obj.symbols_list)
        interface.push_back(&objs); 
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