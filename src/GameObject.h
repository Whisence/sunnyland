#ifndef GAME_OBJECT
#define GAME_OBJECT
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include "Vertex.h"
#include <iostream>
//#include "ObjectManager.h"
class GameObject{
public:
    int ID;
    int width = 1; //Ширина в пикселях
    int height = 1; //Высота в пикселях
    int xpos = 0;//Позиция в пикселях по X
    int ypos = 0;//Позиция в пикселях по Y
    GLuint textureID;
    void setPixelSize(int width, int height) {this->width = width; this->height = height;}
    void setPixelPos(int xpos, int ypos) {this->xpos = xpos; this->ypos = ypos;}
    void setTexture(GLuint texID) { textureID = texID; }
    GameObject();
    GameObject(int _xpos, int _ypos, int _width, int _height ) : xpos(_xpos), ypos(_ypos), width(_width), height(_height){}
    virtual ~GameObject() = default;
    
    
protected:
    
};
//Для вывода в cout
inline std::ostream& operator<<(std::ostream& os, const GameObject& o){
    os << "Игровой объект\n"<<
    "Позиция x: " << o.xpos << " в y: " << o.ypos <<
    "\n Размер x: " << o.width << " в y: " << o.height <<
    "\n";
    return os;
};
#endif