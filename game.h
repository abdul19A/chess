#pragma once
#include "textures.h"
#include "states.h"
#include "player.h"
#include "position.h"

class ChessGame{
  friend class ChessViewer;
  protected:
  ChessTexture texture;
  ChessPosition currentPosition;
  
  // displaying board/pieces
  Vector2 topLeftOffset;
  float gridSize;
  
  // displaying last move
  Move lastMove;
  
  public:
  ChessGame(Vector2 offset, float boardScale, 
          std::string FEN = DEFAULT_FEN,
          std::string piecesPNG=DEFAULT_PIECES_PNG)
   : lastMove(INVALID_MOVE),
     topLeftOffset(offset),
     gridSize(texture.getGridSize()),
     texture(piecesPNG, boardScale),
     currentPosition(FEN)
     {}

  virtual void update() = 0;
};