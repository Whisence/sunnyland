#ifndef GAME_OBJECT
#define GAME_OBJECT
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include "Vertex.h"
class GameObject{
public:
    glm::vec2 pos = glm::vec2 (0.0f, 0.0f);
    glm::vec2 size = glm::vec2 (1.0f, 1.0f);
    glm::vec2 speed;
    GLuint VAO, VBO;
    int ID;
    
    float angle;
    GameObject();
    virtual ~GameObject() = default;
    virtual void update(float deltaTime);
    virtual void draw();
    void setTexture(GLuint texID) { textureID = texID; }
    void setPosition(float x, float y) {pos.x = x; pos.y = y; updateVertices();}
    void setSize(float x, float y) {size.x = x; size.y = y; updateVertices();}
    virtual void updateVertices();
    
protected:
    Vertex vertices[4];
    
    virtual void Verticesinit();
    virtual void init();
    GLuint textureID;
};
#endif