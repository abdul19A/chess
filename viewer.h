#pragma once
#include "attributes.h"
#include "game.h"

class ChessViewer {
  const ChessGame& game;
  
  void DrawSelected(){
    if (game.interaction.HasSelectedSquare()){
      DrawTextureV(game.texture.getSelectedTexture(), 
                   game.getGridPosition(game.interaction.getHighlightedPosition()), 
                   WHITE);
    }
  }
  void DrawSpot() const{
    if (game.interaction.HasSelectedSquare()){
      Position highlightedSpot = game.interaction.getHighlightedPosition();
      if (!game.currentPosition.isMovingPiece(highlightedSpot)) return; // must have a set of moves
      for (Position move: game.currentPosition.getMoves(highlightedSpot)){
        if (game.currentPosition.getPiece(move) == ' '){
          DrawTextureV(game.texture.getSpotTexture(), game.getGridPosition(move), WHITE);
        }
        else {
          DrawTextureV(game.texture.getSpotTakeTexture(), game.getGridPosition(move), WHITE);
        }
      }
    }
  }
  void DrawMoved() const{
    if (game.lastMove != INVALID_MOVE){
      DrawTextureV(game.texture.getMovedTexture(), game.getGridPosition(game.lastMove.first), WHITE);
      DrawTextureV(game.texture.getMovedTexture(), game.getGridPosition(game.lastMove.second), WHITE);
    }
  }
  void DrawCheck(){
    if (game.currentPosition.getIsInCheck()){
      DrawTextureV(game.texture.getCheckTexture(), game.getGridPosition(game.currentPosition.getKingPosition()), WHITE);
    }
  }
  void DrawPiece(Piece piece, Position pos){
    const auto& pieceTexture = game.texture.getPieceTexture(piece);
    Vector2 tl =game.getGridPosition(pos);
    const PieceAttribute& p_attrib = PiecesAttributes.at(piece);
    tl.x += (game.gridSize - pieceTexture.width)/2;
    tl.y += (game.gridSize - pieceTexture.height)/2;
    //DrawTextureV(pieceTexture, tl, WHITE); <- weird clipping behavior due to float size
    DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);

    #ifdef DEBUG_MODE
      DrawRectangleLines(tl.x, tl.y, pieceTexture.width, pieceTexture.height, RED);
    #endif
  }
  void DrawPieces(){
    const auto& piecesTexture = game.texture.getAllPiecesTexture();
    Vector2 tl;
    Piece p;
    // requires current position, could pass by refrence
    for (int i = 0; i < 64; i++){
      p = game.currentPosition.getPiece(i);
      if (!isValidPiece(p)) continue;

      tl =game.getGridPosition(i);

      const PieceAttribute& p_attrib = PiecesAttributes.at(p);
      const Texture2D& pieceTexture = piecesTexture[p_attrib.textureIndex];
      
      tl.x += (game.gridSize - pieceTexture.width)/2;
      tl.y += (game.gridSize - pieceTexture.height)/2;

      //DrawTextureV(pieceTexture, tl, WHITE); <- weird clipping behavior due to float size
      DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);

      #ifdef DEBUG_MODE
        DrawRectangleLines(tl.x, tl.y, pieceTexture.width, pieceTexture.height, RED);
      #endif
    }
  }
  void DrawPieceWithDraggingAnimation(){
    const auto& piecesTexture = game.texture.getAllPiecesTexture();
    Vector2 tl;
    Piece p;
    // requires current position, could pass by refrence
    for (int i = 0; i < 64; i++){
      p = game.currentPosition.getPiece(i);
      if (!isValidPiece(p)) continue;

      if (game.interaction.IsDragging() && game.interaction.getHighlightedPosition() == i){
        continue; //  just skip this one
      }
      else {
        tl = game.getGridPosition(i); 
      }
    
      const PieceAttribute& p_attrib = PiecesAttributes.at(p);
      const Texture2D& pieceTexture = piecesTexture[p_attrib.textureIndex];
      
      tl.x += (game.gridSize - pieceTexture.width)/2;
      tl.y += (game.gridSize - pieceTexture.height)/2;

      //DrawTextureV(pieceTexture, tl, WHITE); <- weird clipping behavior due to float size
      DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);

      #ifdef DEBUG_MODE
        DrawRectangleLines(tl.x, tl.y, pieceTexture.width, pieceTexture.height, RED);
      #endif
    }

    if (game.interaction.IsDragging()){
      Position pos = game.interaction.getHighlightedPosition();
      if (!isValidPosition(pos)) return;
      Piece p = game.currentPosition.getPiece(pos);
      if (p == ' ') return; 
      const PieceAttribute& p_attrib = PiecesAttributes.at(p);
      const Texture2D& pieceTexture = piecesTexture[p_attrib.textureIndex];
      tl = game.interaction.getMouse();
      tl.x -= game.gridSize/2;
      tl.y -= game.gridSize/2;
      DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);
    }
  }
  void DrawBoard(){
    const auto& boardTexture = game.texture.getBoardTexture();
    DrawTexture(boardTexture,  game.topLeftOffset.x,  game.topLeftOffset.y, WHITE);
  }
  void DrawPromotion(){
    // this is not neccessary for the similair class
    if (game.isPromptingPromotion){
      int i = 0;
      if (game.currentPosition.isWhiteToMove()){ // show for white
        DrawTextureV(game.texture.getPromotionTexture(),game.getGridPosition( game.promotionMove.second), WHITE);
        for (Piece p: Promotion::order) DrawPiece(uncoloredToWhite(p), movePosition( game.promotionMove.second, 0, i++));
      }
      else { // show for black
        DrawTextureV(game.texture.getPromotionTexture(),game.getGridPosition(movePosition( game.promotionMove.second, 0, -4)), WHITE);
        for (Piece p: Promotion::order) DrawPiece(p, movePosition(game.promotionMove.second, 0, i--));
      }
    }
  } 
  void DrawGameOver(){
    if (game.currentPosition.isGameOver()){
      DrawTextureV(game.texture.getGameOverTexture(), game.topLeftOffset, WHITE);
    }
  }
  public:
  ChessViewer(const ChessGame& game) : game(game) {}
  void Draw(){
    // order matters
    DrawBoard();
    DrawSelected();
    DrawMoved();
    DrawCheck();
    //DrawPieces();
    DrawPieceWithDraggingAnimation();
    DrawSpot();
    DrawPromotion();
    DrawGameOver();
  }

};