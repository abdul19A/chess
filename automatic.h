#pragma once
#include <fstream>
#include "game.h"

class ChessAutoGame : public ChessGame{
  std::vector<std::string> pgnStrings;
  std::string startingFEN;
  int arrayPtr;

  void _readPGN(std::string pathToPGN){
    // convers the png string to a 
    std::ifstream pgnFile(pathToPGN);
    if (!pgnFile.is_open()) throw std::runtime_error("Unable to open file: "+pathToPGN);

    std::string line;
    std::string cur;
    // load inputs
    while (std::getline(pgnFile, line)){
      if (line.size() <= 1 || line[0] == '[' || line[0] == ' ') continue; // we dont care about these yet
      do {
        size_t limit = line.find(' ');

        if (limit != std::string::npos){
          cur = line.substr(0, limit);
          if (cur[0] < '0' || cur[0] > '9'){
            pgnStrings.push_back(cur);
          }
          line = line.substr(limit+1);
        }
        else {
          cur = line;
          if (cur[0] < '0' || cur[0] > '9'){
            pgnStrings.push_back(cur);
          }
          line = "";
        }
      } while (line.size() > 1);
    }

    #ifdef DEBUG_MODE
      int i = 0;
      for (std::string s: pgnStrings){
        std::cout <<"("<<s<<')';
      }
      std::cout << std::endl;
    #endif
  }

  public:
  ChessAutoGame(Vector2 topleftOffset,
                 float boardScale, 
                 std::string pathToPGN,
                 std::string FEN = DEFAULT_FEN,
                 std::string piecesPNGPath = DEFAULT_PIECES_PNG
                ) : ChessGame(
                   topleftOffset,
                   boardScale, 
                   FEN, 
                   piecesPNGPath),
                   arrayPtr(0)
                   {
                  _readPGN(pathToPGN);
                  startingFEN = FEN;
                }

  private:
  public:
  bool incrementState(){
    if (arrayPtr >= pgnStrings.size()) return false;
    #ifdef DEBUG_MODE
      std::cout << "Playing Move: "<< pgnStrings.at(arrayPtr) << std::endl;
    #endif
    auto MovePackage = currentPosition.decodeChessMove(pgnStrings.at(arrayPtr));
    Move move = MovePackage.first;
    Promotion::choice promotion = MovePackage.second;
    if (!currentPosition.isValidMove(move.first, move.second)){
      std::ostringstream err;
      err << "Invalid Move Played: ";
      err << pgnStrings.at(arrayPtr);
      throw std::runtime_error(err.str());
    }
    currentPosition.update(move.first, move.second, promotion);
    arrayPtr++;
    return true;
  }
  bool decrementState(){
    if (arrayPtr <= 0) return false;
    int newArrayPtr = arrayPtr-1;
    arrayPtr = 0;
    currentPosition = ChessPosition(startingFEN);
    while (arrayPtr < newArrayPtr) incrementState();
    return true;
  }
  void update(){
    int playerInput = ChessPlayerKeyboardInput::getDirection();
    if (!playerInput) return;
    
    if (playerInput > 0){
      incrementState();
    }
    else {
      decrementState();
    }
  }
  
};