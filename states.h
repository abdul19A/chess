#pragma once
#include <sstream>
#include <iostream>
#include <array>

#include "utils/tiny_bitset.h"
#include "attributes.h"

typedef std::array<Piece, 64> StateArray;
class ChessState{ 
    // class for storing chess states
    private:
    StateArray stateArray; // a8 = 0 h1 = 63
    uint16_t halfMoveCounter; // max number of FULL moves is 2 ^ 15 = 32768, parity decides who to move
    Position enpassantMove; // position behind enpassantable pawn (0-64)
    tiny_bitset castlingMove; // who can castle 0000 
    uint8_t fiftyMoveRuleCounter; // 50 move rule // small counter
  
    public: 
    void populateWithFEN(std::string FEN){
        // inputs a valid FEN string
        std::istringstream iss(FEN);

        std::string stateArrayString;    iss >> stateArrayString;
        std::string toMoveString;        iss >> toMoveString;
        std::string castlingMoveString;  iss >> castlingMoveString;
        std::string enpassantMoveString; iss >> enpassantMoveString;
        std::string fiftyMoveRuleCounterString;  iss >> fiftyMoveRuleCounterString;
        std::string numFullMovesString;  iss >> numFullMovesString;
        
        // fill state array
        int pieceCounter = 0;
        for (const char c: stateArrayString){
            if ('1' <= c && c <= '8'){
                int numSkips =  c - '0';
                // fill skips with spaces
                for (int i = 0; i < numSkips; i++) stateArray[pieceCounter+i] = ' ';
                pieceCounter += numSkips;
            }
            else if (isValidPiece(c)){
                stateArray[pieceCounter] = c;
                pieceCounter++;
            }
            else if (c != '/')
                throw std::runtime_error("Invalid Character in State Array String");
            // ignore '/'
        }
        // fill num half moves
        if (toMoveString == "b"){
            this->halfMoveCounter = 1;
        }
        else if (toMoveString == "w"){
            this->halfMoveCounter = 0;
        }
        else {
            throw std::runtime_error("Invalid character in To Move string");
        }
        
        if (!isNumeric(numFullMovesString))
            throw std::runtime_error("Non-Numeric value in Num of full moves");
        else 
            this->halfMoveCounter += (stoi(numFullMovesString)-1) * 2; // starts at 1 idk why
        
        // fill enpassant move
        if (isValidPositionString(enpassantMoveString)){
            this->enpassantMove = getIndexPosition(enpassantMoveString.substr(0, 2));
        }
        else if(enpassantMoveString == "-") 
            this->enpassantMove = -1; // aka invalid move;
        else
            throw std::runtime_error("Invalid character in enpassant string");
        
        // fill castling rights 
        this->castlingMove.reset();
        if (castlingMoveString != "-"){
            for (const char c: castlingMoveString){
                switch (c){
                    case 'K': castlingMove.flip(0); break;
                    case 'Q': castlingMove.flip(1); break;
                    case 'k': castlingMove.flip(2); break;
                    case 'q': castlingMove.flip(3); break;
                    default: throw std::runtime_error("Invalid character in castling string");
                }
            }
        }
        // fill last pawn move
        if (!isNumeric(fiftyMoveRuleCounterString))
            throw std::runtime_error("Non-Numeric value in Num of full moves");
        else 
            this->fiftyMoveRuleCounter = stoi(fiftyMoveRuleCounterString); // starts at 1 idk why
    }
    std::string getFEN(){
        std::ostringstream oss;
        int spaceCount;
        char curPiece;
        // piece array
        for (int i = 0; i < 64; i+=8){
            if (i > 0) oss << "/";
            spaceCount = 0;
            for (int j = 0; j < 8; j++){
                curPiece = this->stateArray[j+i];
                if (curPiece == ' '){
                    spaceCount++;
                }
                else{
                    if (spaceCount > 0){
                        oss << spaceCount;
                    }
                    spaceCount = 0;
                    oss << curPiece;
                }
            }
            if (spaceCount > 0){
                oss << spaceCount;
            }
        }
        // to move
        oss << " ";
        if (isWhiteToMove()){
            oss << "w";
        }
        else {
            oss << "b";
        }
        
        // castling
        oss << " ";
        if (castlingMove.any()){
            if (castlingMove.at(0)) oss << "K";
            if (castlingMove.at(1)) oss << "Q";
            if (castlingMove.at(2)) oss << "k";
            if (castlingMove.at(3)) oss << "q";
        }
        else{
            oss << "-";
        }
        // enpassant
        oss << " ";
        if (isValidPosition(this->enpassantMove)){
            oss << getChessPosition(this->enpassantMove);
        }
        else {
            oss << "-";
        }
        // num pawn moves
        oss << " ";
        oss << (int)this->fiftyMoveRuleCounter;

        // num full moves
        oss << " ";
        oss << (int)(this->halfMoveCounter)/2+1;

        return oss.str();
    }
    ChessState(std::string FEN=DEFAULT_FEN){
        populateWithFEN(FEN);
    };
    ChessState(const ChessState& other){
        for (int i = 0; i < 64; i++) this->stateArray[i] = other.stateArray[i];
        this->halfMoveCounter = other.halfMoveCounter;
        this->enpassantMove = other.enpassantMove;
        this->castlingMove = other.castlingMove;
        this->fiftyMoveRuleCounter = other.fiftyMoveRuleCounter;
    }
    ChessState& operator=(const ChessState& other){
        if (this == &other) return *this;
        this->stateArray           = other.stateArray;
        this->halfMoveCounter      = other.halfMoveCounter;
        this->enpassantMove        = other.enpassantMove;
        this->castlingMove         = other.castlingMove;
        this->fiftyMoveRuleCounter = other.fiftyMoveRuleCounter;
        return *this;
    }
    void printRawBoard(){
        for (int j = 0; j < 8; j++){
            for (int i = 0; i < 8; i++) std::cout << "+--";
            std::cout << "+" << std::endl;
            for (int i = 0; i < 8; i++){
                std::cout << "| " << stateArray[j*8+i];
            }
            std::cout << "|" << std::endl;
        }
        for (int i = 0; i < 8; i++) std::cout << "+--";
        std::cout << "+" << std::endl;;
    }
    void print() const{
        //printRawBoard();
        std::cout 
        << "enpassantMove: " << getChessPosition(enpassantMove) << '\n'// position behind enpassantable pawn (0-64)
        << " castlingMove: " << castlingMove << '\n' // who can castle 0000
        << "fiftyMoveRuleCounter : " << (int)fiftyMoveRuleCounter << '\n'// 50 move rule
        << "halfMoveCounter : " << (int)halfMoveCounter << '\n' // max number of FULL moves is 2 ^ 15 = 32768, parity is who is to move
        << std::endl;
    }
    inline Piece getPiece(Position indexPosition) const{
        return this->stateArray[indexPosition];
    }
    inline bool isEmptySpot(Position indexPosition) const{
        return getPiece(indexPosition) == ' ';
    }
    inline bool isWhitePiece(Position indexPosition) const{
        return isWhiteColor(getPiece(indexPosition));
    }
    inline bool isBlackPiece(Position indexPosition) const{
        return isBlackColor(getPiece(indexPosition));
    }
    inline bool isWhiteToMove() const{
        return this->halfMoveCounter % 2 == 0;
    }
    inline bool isPieceToMove(Position indexPosition) const{
        return (isWhiteToMove() && isWhitePiece(indexPosition)) || (!isWhiteToMove() && isBlackPiece(indexPosition));
    }
    inline bool canCastleQueenside(bool isWhite) const{
        if (isWhite) return castlingMove.at(1);
        else return castlingMove.at(3);
    }
    inline bool canCastleKingside(bool isWhite) const{
        if (isWhite) return castlingMove.at(0);
        else return castlingMove.at(2);
    }
    inline Position getEnpassantPosition() const {
        return this->enpassantMove; 
    }
    inline int getFiftyMoveRuleCounter() const{
        return this->fiftyMoveRuleCounter;
    }
    inline int calculatePieceAdvantage() const {
        int count = 0;
        for (const Piece p: this->stateArray){
            if (p == ' ') continue;
            count += PiecesAttributes.at(p).value;
        }
        return count;
    }
    inline int getNumberMoves() const{
        return this->halfMoveCounter / 2;
    }
    inline const StateArray& getStateArray() const{
        return this->stateArray;
    }
    protected:
    inline void clearEnpassantPosition() {
        this->enpassantMove = INVALID_POS; 
    }
    inline void setEnpassantPosition(Position newPos) {
        this->enpassantMove = newPos; 
    }
    inline void incrementHalfMove() {
        this->halfMoveCounter++;
    }
    inline void incrementFiftyMoveRule(){
        this->fiftyMoveRuleCounter++;
    }
    inline void resetFiftyMoveRule(){
        this->fiftyMoveRuleCounter = 0;
    }
    inline void disableQueensideCastle(bool isWhite){
        if (isWhite) castlingMove.reset(1);
        else castlingMove.reset(3);
    }
    inline void disableKingsideCastle(bool isWhite){
        if (isWhite) castlingMove.reset(0);
        else castlingMove.reset(2);
    }
    inline void killPiece(Position from){
        this->stateArray[from] = ' ';
    }
    inline void MovePieceRaw(Position from, Position to){
        this->stateArray[to] = this->stateArray[from];
        this->stateArray[from] = ' ';
    }
    inline void PromotePiece(Position from, Position to, Promotion::choice choice){
        switch(choice){
            case Promotion::queen:  this->stateArray[to] = isWhitePiece(from)? 'Q':'q'; break;
            case Promotion::rook:   this->stateArray[to] = isWhitePiece(from)? 'R':'r'; break;
            case Promotion::bishop: this->stateArray[to] = isWhitePiece(from)? 'B':'b'; break;
            case Promotion::knight: this->stateArray[to] = isWhitePiece(from)? 'N':'n'; break;
            default: throw std::runtime_error("Invalid Promotion Choice");
        }
        this->stateArray[from] = ' ';
    }
};
