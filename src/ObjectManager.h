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
    GLuint shaderprogram;
    GLuint shaderprogramfortext;
public:
    void createObject(std::string name, std::string type, float posx, float posy, float sizex, float sizey);
    //функция обновления вершин для всех объектов от изменения размера окна
    //std::vector <GameObject> objects; На будущее надо бы хранить все здесь хз
    std::vector <GameObject*> objects;
    std::vector <GameObject*> interface;
    void addObject(GameObject& obj);
    void addInterface(GameObject& obj);
    void addInterface(TextObject& obj);
    void draw();
    void updateAll();
    void resize_repos(float pixelX,float pixelY);
    void initShaderProgram(){shaderprogram = compileShader();};
    void initShaderProgramforText(){shaderprogramfortext = compileShaderforText();};
    void initshaders(){  initShaderProgram();  initShaderProgramforText();  glUseProgram(shaderprogram);}
    void killshaders(){ glDeleteProgram(shaderprogram); glDeleteProgram(shaderprogramfortext);}
};
#endif