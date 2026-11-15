#pragma once
#include <fstream>

#include "game.h"

class ChessAutoGame : public ChessGame{
  void _readPGN(std::string pathToPGN){
    // convers the png string to a 
    std::ifstream pgnFile(pathToPGN);
    if (!pgnFile.is_open()) throw std::runtime_error("Unable to open file");

    std::string line;
    std::ostringstream pgn;
    while (std::getline(pgnFile, line)){
        if (line[0] == '[' || line[0] == '\n') continue; // we dont care about these yet
        pgn << line;
    }
    std::string pgnStr = pgn.str();
    for (int i = 0; i < pgnStr.size(); i++){
      std::cout << pgnStr << std::endl;
    }
  }
  public:
  ChessAutoGame(Vector2 topleftOffset,
                 float boardScale, 
                 std::string pathToPGN,
                 std::string FEN = DEFAULT_FEN,
                 std::string piecesPNGPath = DEFAULT_PIECES_PNG
                ) : ChessGame(topleftOffset, boardScale, FEN, piecesPNGPath){
                  _readPGN(pathToPGN);
                }
};