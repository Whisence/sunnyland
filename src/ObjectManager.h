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
    float pixelX = 1f;
    float pixelY = 1f;
    GLuint shaderprogram;
    GLuint shaderprogramfortext;
public:
    GLuint VAO, VBO; //Единый буфер для всех объектов
    GLuint txtVAO, txtVBO; //Отдельный буфер для текста, из за цвета
    void genBuffers();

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
    void initshaders(){  shaderprogram = compileShader();  shaderprogramfortext = compileShaderforText();  glUseProgram(shaderprogram);}
    void deleteshaders(){ glDeleteProgram(shaderprogram); glDeleteProgram(shaderprogramfortext);}
};
#endif