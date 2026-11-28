#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <sstream>

std::string readStringTimedAndEvaluated(std::string s){
    //1. e4 { [%eval 0.18] [%clk 0:03:00] } 1... c6 { [%eval 0.31] [%clk 0:03:00] } 2. Nc3 { [%eval 0.21] [%clk 0:02:56] } 2... d5
    //0   1                                    2  3                                  4   5                                    6
    //1. e4 1... b6 2. d4 
    //0  1  2    3  4   5 6 7
    //4 per move remove #3
    // function is y = 4x+2
    std::string res;
    bool doSkip = false;
    for (char c: s){
        if (c == '{'){
            doSkip = true;
            continue;
        }
        else if (c == '}'){
            doSkip = false;
            continue;
        }
        else if (doSkip){
            continue;
        }

        res += c;
    }
    int x = 0;
    std::string temp;
    std::string finalres;
    std::istringstream issRes(res);
    while (std::getline(issRes, temp, ' ')){
        if (temp == "" || temp[0] == '$') continue;
        if ((x % 4) == 2){
            x++;
            continue;
        }
        finalres += temp;
        if ((x % 4 ) == 3){
            finalres += '\n';
        }
        else if ((x % 4 == 1 || x%4 == 0)){
            finalres += ' ';
        }
        x++;
    }
    return finalres;
}
void ConvertTimedAndEvaluated(std::string filepath, std::string prefix_newfiles = "tempStorage/game_", std::string postfix_newfiles = ".pgn"){
    std::ifstream ifile(filepath);
    std::string cur;
    std::vector<std::string> res;

    int i = 0;
    // filter out the [] values AND add multiline strings together
    while (getline(ifile, cur)){ // delimits '\n'
        if (cur.size() <= 1 || cur.at(0) == '['){
            continue;
        }
        else if (cur.at(0) == '1' && cur.at(1) == '.'){ // fen start
            res.push_back(cur);
            i++;
        }
        else {
            res.at(i-1) += cur; // this is a continued from last string just add it to the last
        }
    }
    ifile.close();

    int j = 0;
    for (const auto& s: res){
        std::string r = readStringTimedAndEvaluated(s);
        std::ofstream f(prefix_newfiles + std::to_string(j++) + postfix_newfiles);
        f << r << std::endl;
        f.close();
    }
    std::cout << "CREATED " << j+1 << " FILES" << std::endl;
}
int main(int argc, char** argv){
    ConvertTimedAndEvaluated(std::string(argv[1]));
}