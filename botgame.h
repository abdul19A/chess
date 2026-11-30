#pragma once
#include "gameplay.h"
#include "bot.h"

class ChessPlayBot : public ChessGamePlay{
  friend class ChessBot;
  ChessBot bot;
  
  public:
  ChessPlayBot(Vector2 offset, float boardScale, int bot_difficulty,
          std::string FEN = DEFAULT_FEN,
          std::string piecesPNG=DEFAULT_PIECES_PNG)
   : ChessGamePlay(offset, boardScale, FEN, piecesPNG), bot(bot_difficulty)
    {}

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