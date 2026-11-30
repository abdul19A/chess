#pragma once
#include "game.h"

class ChessGamePlay : public ChessGame{
  friend class ChessPlayViewer;
  protected:
  ChessPlayerDragMove interaction;
  // pgn
  std::string savedPGN;
  // promotion
  bool isPromptingPromotion;
  Move promotionMove;
  public:
  ChessGamePlay(Vector2 offset, float boardScale, 
          std::string FEN = DEFAULT_FEN,
          std::string piecesPNG=DEFAULT_PIECES_PNG)
   : ChessGame(offset, boardScale, FEN, piecesPNG),
     isPromptingPromotion(false),
     promotionMove(INVALID_MOVE),
     savedPGN(),
     interaction(topLeftOffset, boardScale)
     {}
  
  protected:
  bool handlePromotion(Move playedMove){ 
    if (currentPosition.isPromotingPiece(playedMove.first)){
      this->isPromptingPromotion = true;
      this->promotionMove = playedMove;
      return false;
    }
    else {
      return true;
    }
  }
  bool SelectPromotionPiece(){
    bool playedMove = false;
    Position selectedSquare = interaction.getHighlightedPosition();
      Promotion::choice chosen = currentPosition.getPromotion(selectedSquare, this->promotionMove.second);
      if (chosen == Promotion::none){
        interaction.resetMove();
      }
      else {
        // select this move with this promotion
        currentPosition.update(this->promotionMove.first, this->promotionMove.second, chosen);
        lastMove = this->promotionMove; 
        playedMove = true;
      }
      // resets either way, if it promotes or doesnt
      this->promotionMove = INVALID_MOVE;
      this->isPromptingPromotion = false;
      return playedMove;
  }
  bool PlayMove(){
    Move move = interaction.getLastMove();
    if (currentPosition.isValidMove(move.first, move.second) && handlePromotion(move)){
      currentPosition.update(move.first, move.second);
      lastMove = move;
      return true;
    } 
    else {
      interaction.resetMove();
      return false;
    }
  }
  void documentMove(){
    if (!currentPosition.isWhiteToMove()){ // this gets the last move so get the other color
      savedPGN += std::to_string(currentPosition.getNumberMoves()+1) + ". " + currentPosition.getLastMoveString() + " ";
    }
    else{
      savedPGN += currentPosition.getLastMoveString() + "\n";
    }
  }
  public:
  std::string getPGN(){
    return savedPGN;
  }
  void update(){
    if (!interaction.populatePlayerInput()){
      return; // early out, no given input causes no update
    }
    // handle selecting option for promotion
    bool playedMove = false;
    if (interaction.HasSelectedSquare() && this->isPromptingPromotion){
      playedMove = SelectPromotionPiece();
      
    }
    // a valid non-promoting move is played
    else if (interaction.HasCompletedMove()){
      playedMove = PlayMove();
    }

    if (playedMove){
      documentMove();  
    }

    #ifdef DEBUG_MODE
      std::cout << "---- Interaction ----" << std::endl;
      interaction.print();
      //std::cout << "--- About Positon ---" << std::endl;
      currentPosition.print(interaction.getHighlightedPosition());
      std::cout << "---------------------" << std::endl;
    #endif  
  } 
};