#include "ObjectManager.h"

void ObjectManager::genBuffers(){
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenVertexArrays(1,&txtVAO);
    glGenBuffers(1,&txtVBO);
}










void ObjectManager::draw(){
    for (auto* obj : objects) obj->draw();
}
void ObjectManager::addObject(GameObject& obj){
    objects.push_back(&obj); 
}
void ObjectManager::addInterface(GameObject& obj){
    interface.push_back(&obj); 
}
void ObjectManager::addInterface(TextObject& obj){
    for (auto& objs : obj.symbols_list)
        interface.push_back(&objs); 
}
//void ObjectManager::deleteInterface(TextObject& obj){
    
//}
void ObjectManager::createObject(std::string name, std::string type, float posx, float posy, float sizex, float sizey){
    return;
}

void ObjectManager::updateAll(){
    glUseProgram(shaderprogram);
    for (auto* obj : objects){ 
        obj->draw();
    }
    for (auto* obj : interface){ 
        if (auto* sym = dynamic_cast<SymbolObject*>(obj)) glUseProgram(shaderprogramfortext);
        else glUseProgram(shaderprogram);
        obj->draw();
    }
}
void ObjectManager::resize_repos(float pixelX, float pixelY){
    this->pixelX = pixelX; this->pixelY = pixelY;
    for (auto* obj : objects){
        obj->setSize(obj->width*pixelX, obj->height*pixelY);
        obj->setPosition(obj->xpos*pixelX, obj->ypos*pixelY);
    }
    for (auto* obj : interface){
        obj->setSize(obj->width*pixelX, obj->height*pixelY);
        obj->setPosition(obj->xpos*pixelX, obj->ypos*pixelY);
    }
}