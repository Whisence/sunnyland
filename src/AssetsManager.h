#ifndef ASSETS_MANAGER
#include <string>
#include "BuildMode.h"
#include <vector>
std::vector<std::string> assetList;
const char* asset(std::string assetpath){
    std::string path;
    if (std::string(BUILD_MODE) == "Debug"){
        path = "../assets/";
    }
    else path = "./assets/";
    path = path + assetpath;
    assetList.push_back( path );
    return assetList.back().c_str();
}
#endif