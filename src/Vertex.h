#ifndef VERTEX
#define VERTEX
#include <glm/glm.hpp>

struct Vertex{
    glm::vec2 pos; //Координаты позиции
    glm::vec2 tex; //Координаты текстуры
};
struct VertexRGB{
    glm::vec2 pos;
    glm::vec2 tex;
    glm::vec3 col;
};
struct VertexRGBA{
    glm::vec2 pos;
    glm::vec2 tex;
    glm::vec4 color;
};
#endif