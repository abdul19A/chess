#pragma once

#include <string>
#include <exception>

std::string getGameParentDirectory(std::string filePath){
    // assumes file is stored in build/### and resources dir is a sibling
    if (filePath[0] == '.'){ // relative path, return nothing
        return "";
    }
    int count = 0;
    int index = -1;
    for (int i = filePath.size(); i >= 0; i--){
        if (filePath[i] == '/'){
            count++;
        }
        if (count >= 2){
            index = i;
            break;
        }
    }
    std::string buildPath = "/build/";
    std::string rem = filePath.substr(index, buildPath.size());
    if (index == -1 || rem != buildPath) throw std::runtime_error("Executable has no \"/build/\" path");
    return filePath.substr(0, index+1);
}