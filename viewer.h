#pragma once
#include "attributes.h"
#include "gameplay.h"
class ChessViewer {
  protected:
  const ChessGame& game;
  inline Vector2 getGridPosition(Position pos) const{
    return Vector2{
      (pos % 8) * game.gridSize + game.topLeftOffset.x,
      (pos / 8) * game.gridSize + game.topLeftOffset.y
    };
  }
  inline Vector2 getGridCenter(Position pos) const{
    return Vector2{
      (pos % 8) * game.gridSize + game.topLeftOffset.x + game.gridSize/2,
      (pos / 8) * game.gridSize + game.topLeftOffset.y + game.gridSize/2
    };
  }

  void DrawMoved() const{
    if (game.lastMove != INVALID_MOVE){
      DrawTextureV(game.texture.getMovedTexture(), getGridPosition(game.lastMove.first), WHITE);
      DrawTextureV(game.texture.getMovedTexture(), getGridPosition(game.lastMove.second), WHITE);
    }
  }
  void DrawCheck(){
    if (game.currentPosition.getIsInCheck()){
      DrawTextureV(game.texture.getCheckTexture(), getGridPosition(game.currentPosition.getKingPosition()), WHITE);
    }
  }
  void DrawPiece(Piece piece, Position pos){
    const auto& pieceTexture = game.texture.getPieceTexture(piece);
    Vector2 tl = getGridPosition(pos);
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

      tl =getGridPosition(i);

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
  void DrawBoard(){
    const auto& boardTexture = game.texture.getBoardTexture();
    DrawTexture(boardTexture,  game.topLeftOffset.x,  game.topLeftOffset.y, WHITE);
  }
  void DrawGameOver(){
    if (game.currentPosition.isGameOver()){
      DrawTextureV(game.texture.getGameOverTexture(), game.topLeftOffset, WHITE);
    }
  }
  public:
  ChessViewer(const ChessGame& game) : game(game) {}
  void Draw(){
    DrawBoard();
    DrawMoved();
    DrawCheck();
    DrawGameOver();
  }
};
class ChessPlayViewer : ChessViewer{
  const ChessGamePlay& gamePlay;
  void DrawSelected(){
    if (gamePlay.interaction.HasSelectedSquare()){
      DrawTextureV(gamePlay.texture.getSelectedTexture(), 
                   getGridPosition(gamePlay.interaction.getHighlightedPosition()), 
                   WHITE);
    }
  }
  void DrawSpot(){
    if (gamePlay.interaction.HasSelectedSquare()){
      Position highlightedSpot = gamePlay.interaction.getHighlightedPosition();
      if (!gamePlay.currentPosition.isMovingPiece(highlightedSpot)) return; // must have a set of moves
      for (Position move: gamePlay.currentPosition.getMoves(highlightedSpot)){
        if (gamePlay.currentPosition.getPiece(move) == ' '){
          DrawTextureV(gamePlay.texture.getSpotTexture(), getGridPosition(move), WHITE);
        }
        else {
          DrawTextureV(gamePlay.texture.getSpotTakeTexture(), getGridPosition(move), WHITE);
        }
      }
    }
  }
  void DrawPieceWithDraggingAnimation(){
    const auto& piecesTexture = gamePlay.texture.getAllPiecesTexture();
    Vector2 tl;
    Piece p;
    // requires current position, could pass by refrence
    for (int i = 0; i < 64; i++){
      p = gamePlay.currentPosition.getPiece(i);
      if (!isValidPiece(p)) continue;

      if (gamePlay.interaction.IsDragging() && gamePlay.interaction.getHighlightedPosition() == i){
        continue; //  just skip this one
      }
      else {
        tl = getGridPosition(i); 
      }
    
      const PieceAttribute& p_attrib = PiecesAttributes.at(p);
      const Texture2D& pieceTexture = piecesTexture[p_attrib.textureIndex];
      
      tl.x += (gamePlay.gridSize - pieceTexture.width)/2;
      tl.y += (gamePlay.gridSize - pieceTexture.height)/2;

      //DrawTextureV(pieceTexture, tl, WHITE); <- weird clipping behavior due to float size
      DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);

      #ifdef DEBUG_MODE
        DrawRectangleLines(tl.x, tl.y, pieceTexture.width, pieceTexture.height, RED);
      #endif
    }
    
  }
  void DrawDraggedPiece(){
    if (gamePlay.interaction.IsDragging()){
      Position pos = gamePlay.interaction.getHighlightedPosition();
      if (!isValidPosition(pos)) return;
      Piece p = gamePlay.currentPosition.getPiece(pos);
      if (p == ' ') return; 
      const Texture2D& pieceTexture = gamePlay.texture.getPieceTexture(p);
      Vector2 tl = gamePlay.interaction.getMouse();
      tl.x -= gamePlay.gridSize/2;
      tl.y -= gamePlay.gridSize/2;
      DrawTextureV(pieceTexture, {std::floor(tl.x), std::floor(tl.y)}, WHITE);
    }
  }
  void DrawPromotion(){
    // this is not neccessary for the similair class
    if (gamePlay.isPromptingPromotion){
      int i = 0;
      if (gamePlay.currentPosition.isWhiteToMove()){ // show for white
        DrawTextureV(gamePlay.texture.getPromotionTexture(),getGridPosition( gamePlay.promotionMove.second), WHITE);
        for (Piece p: Promotion::order) DrawPiece(uncoloredToWhite(p), movePosition( gamePlay.promotionMove.second, 0, i++));
      }
      else { // show for black
        DrawTextureV(gamePlay.texture.getPromotionTexture(),getGridPosition(movePosition( gamePlay.promotionMove.second, 0, -4)), WHITE);
        for (Piece p: Promotion::order) DrawPiece(p, movePosition(gamePlay.promotionMove.second, 0, i--));
      }
    }
  } 
  public:
  ChessPlayViewer(const ChessGamePlay& game) : ChessViewer(game) , gamePlay(game){}
  void Draw(){
    // order matters
    DrawBoard();
    DrawSelected();
    DrawMoved();
    DrawCheck();
    //DrawPieces();
    DrawPieceWithDraggingAnimation(); // interactable
    DrawSpot(); // interactable
    DrawDraggedPiece(); // interactable
    DrawPromotion(); //interactable 
  }
};