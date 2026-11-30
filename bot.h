#pragma once
#include "botgame.h"

class ChessBot{
    int bot_difficulty;
    public:
    ChessBot(int bot_difficulty) : bot_difficulty(bot_difficulty) {};
    private:
    float evaluateBasedOnMaterial(const ChessPosition& position) const {
        const StateArray& pieces = position.getStateArray();
        float result = 0.0f;
        for (const Piece p: pieces){
            if (p == ' ' || getUncoloredPiece(p) == 'k') continue;
            result += PiecesAttributes.at(p).value;
        }
        return result;
    }
    public:
    float evaluatePosition(const ChessPosition& position) const{
        // negative is for black, positive is for white
        float sum = 0.0f;
        sum += evaluateBasedOnMaterial(position);
        return sum;
    }

    MovePackage chooseMove(const ChessPosition& position){
        const StateArray& pieces = position.getStateArray();
        std::set<MovePackage> mvpkg = position.getAllPossibleNextMoves();
    }
};