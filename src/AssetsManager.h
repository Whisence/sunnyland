#ifndef ASSETS_MANAGER
#include <string>
#include "BuildMode.h"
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
#endif