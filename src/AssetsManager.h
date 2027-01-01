#ifndef ASSETS_MANAGER
#define ASSETS_MANAGER

#include <glad/glad.h>
#include <string>
#include "BuildMode.h"
#include "src/textures.h"
#include <vector>
#include <filesystem>

std::vector<std::string> assetList;
const char* asset(std::string assetpath){
    std::string path;
    if (std::string(BUILD_MODE) == "Debug"){
        path = "../assets/";
    }
    else path = "assets/";//else path = std::filesystem::current_path;
    path = path + assetpath;
    assetList.push_back( path );
    return assetList.back().c_str();
}

std::vector<Texture> textures;
void addTexture(std::string _name, GLuint _index ) {textures.push_back(Texture(_name,_index));};
GLuint getTexture(std::string _name){
    for (auto& _texture : textures){
        if (_texture.name == _name) return _texture.index;
    }
    return 0;
}
#endif