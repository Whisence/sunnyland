#ifndef TEXTURES
#define TEXTURES
#include <glad/glad.h>
#include <string>
struct Texture{
    std::string name;
    GLuint index;
    Texture(std::string _name, GLuint _index){
        name = _name;
        index = _index;
    }
};

#endif