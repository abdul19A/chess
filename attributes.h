#pragma once

#include <map>
#include <set>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <cmath>

namespace Input{
    const double delay = 0.225;
}
typedef char Piece;
typedef uint8_t Position;
typedef std::pair<Position, Position> Move;
typedef std::pair<Position, std::set<Position>> Moves;  

const Position INVALID_POS = 0xFF;
const Move INVALID_MOVE = Move(INVALID_POS, INVALID_POS);

std::string DEFAULT_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
std::string DEFAULT_PIECES_PNG = "resources/chesspieces.png";
std::string DEFAULT_PGN_LOG_FOLDER = "pgndata/";

namespace Promotion{
    enum choice: char{
        none,
        queen,
        knight,
        rook,
        bishop
    };
    std::vector<Piece> order = {'q','n','r','b'};
}

struct MovePackage{
    Position from;
    Position to;
    Promotion::choice promotionChoice;
    MovePackage(Position from, Position to, Promotion::choice promotionChoice) : from(from), to(to), promotionChoice(promotionChoice) {};
    MovePackage(Position from, Position to) : from(from), to(to), promotionChoice(Promotion::none) {};
};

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
inline char        getFile                 (Position col){
    return 'a' + col;
}
inline char        getRank                 (Position row){
    return '1' +(7-row);
}
inline std::string getChessPosition        (Position p){
    std::string s = "??"; 
    if (p >= 64) return s;
    s[0] = getFile(getCol(p));
    s[1] = getRank(getRow(p));
    return s;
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
    return p + ('A' - 'a');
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
inline bool        isValidRank             (Position rank){
    return rank >= '1' && rank <= '8'; 
}
inline bool        isValidFile             (Position file){
    return file >= 'a' && file <= 'h'; 
}

Promotion::choice getPromotionChoice(Piece p){
    switch (p){
        case 'Q': return Promotion::queen;
        case 'N': return Promotion::knight;
        case 'R': return Promotion::rook;
        case 'B': return Promotion::bishop;
        default:
            throw std::runtime_error("Invalid Promotion Choice");
    }
}