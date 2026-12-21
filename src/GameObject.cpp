#include <glad/glad.h>
#include "GameObject.h"
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include "Vertex.h"


GameObject::GameObject()
    : pos(0.0f), size(1.0f), speed(0.0f), angle(0.0f)
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        init();
    }
void GameObject::update(float deltaTime) {
}
void GameObject::draw() {
    if (textureID == 0) return; // нет текстуры – не рисуем
    glBindVertexArray(VAO);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);
}
void GameObject::Verticesinit(){
        vertices[0] = {{pos.x - size.x / 2, pos.y + size.y / 2}, {0.0f, 1.0f}};   // левый верх
        vertices[1] = {{pos.x - size.x / 2, pos.y - size.y / 2}, {0.0f, 0.0f}};   // левый низ
        vertices[2] = {{pos.x + size.x / 2, pos.y - size.y / 2}, {1.0f, 0.0f}};   // правый низ
        vertices[3] = {{pos.x + size.x / 2, pos.y + size.y / 2}, {1.0f, 1.0f}};   // правый верх
}
void GameObject::init()
{
    Verticesinit();
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    // Атрибут 0: позиция (2 float)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    // Атрибут 1: текстурные координаты (2 float)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    updateVertices();
}
void GameObject::updateVertices() {
    Verticesinit();
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    // атрибуты настраивать повторно не нужно (они уже заданы)
    
}

//Тест для вывода cout с помощью перегрузки ostream
/*std::ostream& operator<<(std::ostream& os, const GameObject& o){
    os << "Игровой объект\n"<<
    << "Позиция x: " << o.pos.x << " в y: " << o.pos.y <<
    "\n Размер x: " << o.size.x << " в y: " << o.size.y <<
    "\n Размер в пикселях x: " << o.width.x << " в y: " << o.height.y <<
    "\n";
    return os
}*/
//В идеале разделить функции отрисовки и хранения данных объекта