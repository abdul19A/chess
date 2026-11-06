#pragma once
#include "textures.h"
#include "states.h"
#include "interactions.h"
#include "position.h"

std::string DEFAULT_GAME_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
std::string DEFAULT_PIECES_PNG = "resources/chesspieces.png";

class ChessGame{
  friend class ChessViewer;
  ChessTexture texture;
  ChessPosition currentPosition;
  ChessPlayerDragMove interaction;
  
  // displaying board/pieces
  Vector2 topLeftOffset;
  float gridSize;
  
  // displaying last move
  Move lastMove;

  // promotion
  bool isPromptingPromotion;
  Move promotionMove;

  public:
  ChessGame(Vector2 offset, float boardScale, std::string FEN = DEFAULT_GAME_FEN)
   : topLeftOffset(offset),
     texture(DEFAULT_PIECES_PNG, boardScale),
     currentPosition(FEN),
     interaction(offset, boardScale),
     gridSize(texture.getGridSize()),
     lastMove(INVALID_MOVE),
     isPromptingPromotion(false),
     promotionMove(INVALID_MOVE)
     {}
  private:
  inline Vector2 getGridPosition(Position pos) const{
    return Vector2{
      (pos % 8) * gridSize + this->topLeftOffset.x,
      (pos / 8) * gridSize + this->topLeftOffset.y
    };
  }
  inline Vector2 getGridCenter(Position pos) const{
    return Vector2{
      (pos % 8) * gridSize + this->topLeftOffset.x + gridSize/2,
      (pos / 8) * gridSize + this->topLeftOffset.y + gridSize/2
    };
  }

  bool handlePromotion(Move playedMove){ 
    if (currentPosition.isPromotionMove(playedMove.first, playedMove.second)){
      this->isPromptingPromotion = true;
      this->promotionMove = playedMove;
      return false;
    }
    else {
      return true;
    }
  }
  void SelectPromotionPiece(){
    Position selectedSquare = interaction.getHighlightedPosition();
      Promotion::choice chosen = currentPosition.getPromotion(selectedSquare, this->promotionMove.second);
      if (chosen == Promotion::none){
        interaction.resetMove();
      }
      else {
        // select this move with this promotion
        currentPosition.update(this->promotionMove.first, this->promotionMove.second, chosen);
        lastMove = this->promotionMove; 
      }
      // resets either way, if it promotes or doesnt
      this->promotionMove = INVALID_MOVE;
      this->isPromptingPromotion = false;
  }
  void PlayMove(){
    Move move = interaction.getLastMove();
    if (currentPosition.isValidMove(move.first, move.second) && handlePromotion(move)){
        currentPosition.update(move.first, move.second);
        lastMove = move;
    } 
    else {
        interaction.resetMove();
    }
  }
  public:
  void update(){
    if (!interaction.populatePlayerInput()){
      return; // early out, no given input causes no update
    }
    // handle selecting option for promotion
    if (interaction.HasSelectedSquare() && this->isPromptingPromotion){
      SelectPromotionPiece();
    }
    // a valid non-promoting move is played
    else if (interaction.HasCompletedMove()){
      PlayMove();
    }

    #ifdef DEBUG_MODE
      std::cout << "---- Interaction ----" << std::endl;
      interaction.print();
      //std::cout << "--- About Positon ---" << std::endl;
      //currentPosition.print(interaction.getHighlightedPosition());
      std::cout << "---------------------" << std::endl;
    #endif  
  } 
};