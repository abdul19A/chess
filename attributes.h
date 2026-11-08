#pragma once

#include <map>
#include <set>
#include <memory>
#include <string>
#include <utility>
#include <raylib.h>
#include <vector>
#include <cmath>

namespace PieceTextureAttribute{
    const float ALPHA_MIN = 0.4f;
}
namespace BoardTextureAttribute{
    const Color DARK_COLOR = {0x41, 0x79, 0x19, 0xFF};
    const Color LIGHT_COLOR = {0xF2,0xEE,0xE2,0xFF};
    const int BRIGHTNESS = 155;
    const int BLUR = 5;
}
namespace SpotTextureAttribute{
    const float RAD_FRACTION = 0.3f;
    const Color COLOR = {0x30, 0x30, 0x30, 0x7F};
    
    const float RAD_TAKE_INNER = 0.8f;
    const float RAD_TAKE_OUTER = 1.0f;
}
namespace OtherTexturesAttribute{
    const Color MOVED_COLOR     = {0xFF, 0xFF, 0x10, 0x70};
    const Color SELECTED_COLOR  = {0x10, 0xFF, 0xFF, 0x60};
    const Color PROMOTION_COLOR = {0xEF, 0xFE, 0xEE, 0x5F};
    const Color GAME_OVER_COLOR = {0x20, 0x20, 0x20, 0x50};
    const Color CHECK_COLOR     = {0xFF, 0x10, 0x10, 0xFF}; 
    const float CHECK_OPACITY   = 0.4f; 
}
namespace Input{
    const double delay = 0.05;
}
typedef char Piece;
typedef uint8_t Position;
typedef std::pair<Position, Position> Move;
typedef std::pair<Position, std::set<Position>> Moves; 

const int UPPERCASE_CONSTANT = 'A' - 'a';
const Position INVALID_POS = 0xFF;
const Move INVALID_MOVE = Move(INVALID_POS, INVALID_POS);

namespace Promotion{
    enum choice{
        none,
        queen,
        knight,
        rook,
        bishop
    };
    std::vector<Piece> order = {'q','n','r','b'};
}

struct PieceAttribute{
    short value;
    unsigned int textureIndex;
    float textureScale;
    PieceAttribute(short value, unsigned int textureIndex, float textureScale) : value(value), textureIndex(textureIndex), textureScale(textureScale) {};
};
const float PieceBaseScale = 0.95f;
const std::string PieceTextureOrder = "rbqknpRBQKNP";
const std::map<Piece, PieceAttribute> PiecesAttributes{
  {'r', {-5    , 0 , 0.80f*PieceBaseScale}},
  {'b', {-3    , 1 , 0.85f*PieceBaseScale}},
  {'q', {-8    , 2 , 0.90f*PieceBaseScale}},
  {'k', {-10000, 3 , 0.90f*PieceBaseScale}},
  {'n', {-3    , 4 , 0.85f*PieceBaseScale}},
  {'p', {-1    , 5 , 0.80f*PieceBaseScale}},
  {'R', {5     , 6 , 0.80f*PieceBaseScale}},
  {'B', {3     , 7 , 0.85f*PieceBaseScale}},
  {'Q', {8     , 8 , 0.90f*PieceBaseScale}},
  {'K', {10000 , 9 , 0.90f*PieceBaseScale}},
  {'N', {3     , 10, 0.85f*PieceBaseScale}},
  {'P', {1     , 11, 0.80f*PieceBaseScale}},
};

inline bool        isValidPositionString   (std::string s){
    // checks if a position string (like a8) is valid
    if (s.size() != 2) return false;
    return (s[0] <= 'h' && s[0] >= 'a' && s[1] <= '8' && s[1] >= '1');
}
inline bool        isValidPosition         (Position s){
    // checks if the position is within range
    return s < 64;
}
inline Position    getIndexPosition        (std::string s){
    // converts chess notation a8-h1 to a number 0-63
    return ((s[0]-'a')) + ((7-(s[1]-'1'))*8);
}
inline std::string getChessPosition        (Position p){
    std::string s = "??"; 
    if (p >= 64) return s;
    s[0] = 'a' + (p % 8);
    s[1] = '1' + (7-(p / 8));
    return s;
}
inline Position    movePosition            (Position from, int dx, int dy) {
    int x = dx + (from % 8);
    if (x >= 8 || x < 0) return INVALID_POS;
    int y = dy + (from / 8);
    if (y >= 8 || y < 0) return INVALID_POS;
    return static_cast<int>(x + y * 8);
}
inline bool        isNumeric               (std::string s){
    if (s == "") return false;
    for (char c: s){
        if (c > '9' || c < '0') return false;
    }
    return true;
}
inline bool        isValidPiece            (Piece c){
    return (PiecesAttributes.find(c) != PiecesAttributes.end());
}
inline Position    getRow                  (Position p){
    return p / 8; 
}
inline Position    getCol                  (Position p){
    return p % 8; 
}
inline bool        isOppositeColor         (Piece left, Piece right){
    return ((left < 'a') ^ (right < 'a')) && left != ' ' && right != ' '; // both lower = false both upper = false
}
inline bool        isSameColor             (Piece left, Piece right) {
    return !((left < 'a') ^ (right < 'a')) && left != ' ' && right != ' ';
}
inline bool        isWhiteColor            (Piece p){
    return 'A' < p && 'Z' > p;
}
inline bool        isBlackColor            (Piece p){
    return 'a' < p && 'z' > p;
}
inline Piece       uncoloredToWhite        (Piece p){
    return p + UPPERCASE_CONSTANT;
}
inline Piece       getPieceFromTextureIndex(int index){
    return PieceTextureOrder[index];
}
inline Piece       getUncoloredPiece       (Piece c){
    if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
    return c;
}
inline Position    getPosition             (Position x, Position y){
    return y * 8 + x;
}
