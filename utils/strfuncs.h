#include <string>

bool isPostfixed(const std::string& str, const std::string& trail){
    if (trail.size() > str.size()){
        return false;
    }
    int strPtr = str.size()-1;
    int trailPtr = trail.size()-1;
    while (trailPtr >= 0){
        if (str[strPtr] != trail[trailPtr]) return false;
        trailPtr--;
        strPtr--;
    }
    return true;
}

bool isPrefixed(const std::string& str, const std::string& pre){
    if (pre.size() > str.size()){
        return false;
    }
    for (int i = 0; i < pre.size(); i++){
        if (str[i] != pre[i]) return false;
    }
    return true;
}

