#ifndef RENDERER
#define RENDERER
#include "shaders.h"
#include "Vertex.h"
#include "ObjectManager.h"
class Renderer{
    private:
        float pixelX, pixelY; //Размеры пикселей
        GLuint VAO, VBO;//Общие буферы для стандартных объектов
        GLuint txtVAO, txtVBO;//Общие буферы для текстовых объектов
        GLuint shaderprogram;//Шейдерная программа
        GLuint textprogram;//Шейдерная программа для текста
    public:
        Renderer();
        ~Renderer();
        void setPixelSize(float newPixelX, float newPixelY){pixelX = newPixelX; pixelY = newPixelY;}
        void createShaders() {shaderprogram = compileShader();  textprogram = compileShaderforText();  glUseProgram(shaderprogram);};
        void deleteShaders() {glDeleteProgram(shaderprogram); glDeleteProgram(textprogram);};
        void genBuffers();
        void fillBuffers();
        void clearBuffers();
        void render();
};
extern Renderer renderer;
#endif