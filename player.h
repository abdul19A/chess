#include <iostream>
#include <raylib.h>

#include "attributes.h"


class ChessPlayerInteraction{
    protected:
    Vector2 topLeftOffset;
    size_t boardSize;
    
    Position selectedFrom;
    Position selectedTo;
    Position promotionSelection;

    bool hasSelectedSquare;
    bool hasCompletedMove;

    Position getMouseBoardPosition(){
        Vector2 mousePosRaw = GetMousePosition();
        Vector2 mousePosRel = {mousePosRaw.x - topLeftOffset.x, mousePosRaw.y - topLeftOffset.y};
        if ((mousePosRel.x < 0 || mousePosRel.x >= boardSize) ||
            (mousePosRel.y < 0 || mousePosRel.y >= boardSize)) {
            return INVALID_POS;
        } 
        
        return (Position)(static_cast<int>((mousePosRel.y/boardSize)*8)*8 + static_cast<int>((mousePosRel.x/boardSize)*8));
    }

    public:
    ChessPlayerInteraction(Vector2 topLeftOffset, size_t boardSize) 
    : topLeftOffset(topLeftOffset), boardSize(boardSize) {
        this->selectedFrom =       INVALID_POS;
        this->selectedTo =         INVALID_POS;
        this->promotionSelection = INVALID_POS;

        this->hasSelectedSquare = false;
        this->hasCompletedMove = false;
    }

    virtual bool populatePlayerInput() = 0;
    inline Vector2 getMouse() const{
        return GetMousePosition();
    }
    bool HasSelectedSquare() const{
        return this->hasSelectedSquare;
    }
    bool HasCompletedMove() const{
        return this->hasCompletedMove;
    }
    Move getLastMove() const{
        if (!this->hasCompletedMove) return {-1, -1};
        return {this->selectedFrom, this->selectedTo};
    }
    Position getHighlightedPosition() const{
        if (!this->hasSelectedSquare) return -1;
        return this->selectedFrom;
    }
    void resetMove(){
        this->hasSelectedSquare = false;
        this->hasCompletedMove = false;
    }
    void print(){
        std::cout << 
        "topLeftOffset    : " << this->topLeftOffset.x << ","
                              << this->topLeftOffset.y << "\n"
        "boardSize        : " << this->boardSize << "\n"
        "selectedFrom     : " << getChessPosition(this->selectedFrom)<<"-"
                              << (int)this->selectedFrom << "\n"
        "selectedTo       : " << getChessPosition(this->selectedTo)  <<"-"
                              <<  (int)this->selectedTo  << "\n"
        "hasSelectedSquare: " << this->hasSelectedSquare << "\n"
        "hasCompletedMove : " << this->hasCompletedMove  << "\n"
        << std::endl;
    }
};
class ChessPlayerClickMove : public ChessPlayerInteraction{
    bool mouseIsDownPreviously;
    public:
    ChessPlayerClickMove(Vector2 topLeftOffset, size_t boardSize) : ChessPlayerInteraction(topLeftOffset, boardSize), mouseIsDownPreviously(false) {}
    bool populatePlayerInput(){
        if (IsMouseButtonUp(MOUSE_BUTTON_LEFT)){
            this->mouseIsDownPreviously = false;    
            return false;
        }
        else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouseIsDownPreviously) return false; // hold click, not a valid input -> noclick
        this->mouseIsDownPreviously = true;

        Position index = getMouseBoardPosition();
        if (index == INVALID_POS) {
            resetMove();
            // if clicked out can keep making moves
            return true;
        } 
        
        if (this->hasSelectedSquare){
            if (this->selectedFrom == index){ // clicked on same spot again
                resetMove();
                return true;
            } 
            this->selectedTo = static_cast<Position>(index);
            this->hasCompletedMove = true;
        }
        else {
            this->selectedFrom = static_cast<Position>(index);
            this->hasCompletedMove = false;
        }
        this->hasSelectedSquare = !this->hasSelectedSquare;
        return true;
    }
};
class ChessPlayerDragMove : public ChessPlayerInteraction{
    Position lastDragPosition;
    bool isDragging;
    double timeSinceLastDelay;
    void resetDelay(){
        this->timeSinceLastDelay = GetTime();
    }
    bool checkDelay(){
        if (GetTime() - this->timeSinceLastDelay < Input::delay){
            return true;
        }
        return false;
    }
    public:
    ChessPlayerDragMove(Vector2 topLeftOffset, size_t boardSize) : 
        ChessPlayerInteraction(topLeftOffset, boardSize),
        lastDragPosition(INVALID_POS),
        isDragging(false)
        {
            resetDelay();
        }
    bool populatePlayerInput(){
        if (checkDelay()){ // this skips a moment to allow mouse not to click after a movement
            resetMove();
            return false;
        }
        if (IsMouseButtonUp(MOUSE_BUTTON_LEFT)){ // pressed up to find piece OR to select "to" piece
            Position index = getMouseBoardPosition();
            if (this->isDragging){ // selected "to" piece
                if (index == INVALID_POS || this->selectedFrom == INVALID_POS) { // dragged to/from nothing
                    this->selectedFrom = INVALID_POS;
                    this->isDragging = false;
                    resetMove();
                    return false;
                }
                else if (index == this->selectedFrom){ // pressed on same position
                    this->isDragging = false; // keep selecting just now we are hovering
                    return true;
                }
                else { // is valid drag from, play this move
                    this->selectedTo = index;
                    this->isDragging = false;
                    this->hasSelectedSquare = false;
                    this->hasCompletedMove = true;
                    resetDelay();
                    return true;
                }
            }
            else  { // just hovering around, mouse up
                return false;
            }
        }
        else if (!this->isDragging){ // pressed down to get a piece
            Position index = getMouseBoardPosition();
            if (index == INVALID_POS){ // clicked on nothing
                resetMove();
                return true;
            }; 

            if (this->hasSelectedSquare){ // we have already selected a square, so this must be a "to" piece, so play it
                this->selectedTo = index;
                this->hasCompletedMove = true;
                this->hasSelectedSquare = false;
                this->isDragging = false;
                resetDelay();
            }
            else { // we have not already selected, so select
                this->selectedFrom = index;
                this->hasCompletedMove = false;
                this->hasSelectedSquare = true;
                this->isDragging = true;
            }
            
            return true;
        }
        return false;
        // we are currently dragging the "from" piece
    }
    bool IsDragging() const{
        return this->isDragging;
    }
};
class ChessPlayerKeyboardInput{
    public:
    ChessPlayerKeyboardInput() {}
    static int getDirection(){
        if (IsKeyReleased(KEY_RIGHT)) return 1;
        if (IsKeyReleased(KEY_LEFT)) return -1;
        return 0;
    }
};