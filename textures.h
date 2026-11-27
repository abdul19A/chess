#pragma once

#include <string>
#include <array>
#include <iostream>
#include <memory>
#include <map>
#include <raylib.h>

#include "attributes.h"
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
    const float CHECK_OPACITY   = 0.1f; 
}

class ChessTexture{
    std::array<Texture2D, 12> pieceTextures;
    Texture2D boardTexture;
    Texture2D selectedTexture;
    Texture2D movedTexture;
    Texture2D checkTexture;
    Texture2D spotTexture;
    Texture2D promotionTexture;
    Texture2D spotTakeTexture;
    Texture2D gameOverTexture;

    int boardSize;
    int boardGridSize;

    bool isLoaded;

    static void _resizeImage(Image* img, float scale) {
        if (img->width > img->height){
            ImageResize(img, scale, static_cast<float>(img->height)/img->width * scale);
        }
        else {
            ImageResize(img, static_cast<float>(img->width)/img->height * scale, scale);
        }
    }

    void _readPiecesImage(std::string piecesFilePath){
        // column ->[R, B, Q, K, N, P] row -> [black, white]
        #ifdef DEBUG_MODE
            std::cout << "SEARCHING PIECES IMAGE AT: " << piecesFilePath << std::endl;
        #endif
        Image chesspiecesImg = LoadImage(piecesFilePath.c_str());
        if (!IsImageValid(chesspiecesImg)) throw std::runtime_error("Invalid Pieces Image: " + piecesFilePath);
        float dx = chesspiecesImg.width/6.0f; // num pieces
        float dy = chesspiecesImg.height/2.0f; // num colors
        Image pieceImg;
        Piece piece;
        for (int y = 0; y < 2; y++){
            for (int x = 0; x < 6; x++){
                pieceImg = ImageFromImage(chesspiecesImg, {dx*x,dy*y, dx, dy});
                piece = getPieceFromTextureIndex(x+y*6);

                ImageAlphaCrop(&pieceImg, PieceTextureAttribute::ALPHA_MIN);
                _resizeImage(&pieceImg, PiecesAttributes.at(piece).textureScale * boardGridSize);
                
                if (!IsImageValid(pieceImg)) throw std::runtime_error("Invalid Piece Image");
                this->pieceTextures[x+y*6] = LoadTextureFromImage(pieceImg);
                
                UnloadImage(pieceImg);
            }
        }
    }
    void _readBoardImage(){

        Image chessboardImg = GenImagePerlinNoise(boardSize, boardSize, 0, 0, 4.0f);
        Image whiteImg = GenImagePerlinNoise(boardSize, boardSize, boardSize*2, boardSize*2, 4.0f);

        ImageColorBrightness(&chessboardImg, BoardTextureAttribute::BRIGHTNESS);   
        ImageBlurGaussian(&chessboardImg, BoardTextureAttribute::BLUR);  
        ImageColorTint(&chessboardImg, BoardTextureAttribute::DARK_COLOR);    

        ImageColorBrightness(&whiteImg, BoardTextureAttribute::BRIGHTNESS);   
        ImageBlurGaussian(&whiteImg, BoardTextureAttribute::BLUR);    
        ImageColorTint(&whiteImg, BoardTextureAttribute::LIGHT_COLOR);    
        
        _resizeImage(&chessboardImg, boardSize);
        _resizeImage(&whiteImg, boardSize); 

        float ds = this->boardGridSize;
        for (int i = 0; i < 8; i++){
            for (int j = 0; j < 8; j++){
                if ((i + j) % 2) continue; // skip odd
                ImageDrawImageRec(&chessboardImg, whiteImg, {ds*i, ds*j, ds, ds}, {ds*i, ds*j}, WHITE);
            }
        }

        if (!IsImageValid(chessboardImg)) throw std::runtime_error("Invalid Board Image");
        this->boardTexture = LoadTextureFromImage(chessboardImg);
        
        UnloadImage(chessboardImg);
        UnloadImage(whiteImg);
    }
    void _createOtherTextures(){

        Image movedImage =     GenImageColor(this->boardGridSize, this->boardGridSize, OtherTexturesAttribute::MOVED_COLOR   );
        Image selectedImage =  GenImageColor(this->boardGridSize, this->boardGridSize, OtherTexturesAttribute::SELECTED_COLOR);
        Image checkImage =     GenImageColor(this->boardGridSize, this->boardGridSize, {0xFF, 0xFF, 0xFF, 0x0});
        Image spotImage =      GenImageColor(this->boardGridSize, this->boardGridSize, {0xFF, 0xFF, 0xFF, 0x0});
        Image spotTakeImage =  GenImageColor(this->boardGridSize, this->boardGridSize, {0xFF, 0xFF, 0xFF, 0x0});
        Image promotionImage = GenImageColor(this->boardGridSize, this->boardGridSize*4, OtherTexturesAttribute::PROMOTION_COLOR);
        Image gameOverImage =  GenImageColor(this->boardSize,     this->boardSize,       OtherTexturesAttribute::GAME_OVER_COLOR);
        // draw circle spot
        ImageDrawCircle(&spotImage,
             this->boardGridSize/2, this->boardGridSize/2, 
             this->boardGridSize*SpotTextureAttribute::RAD_FRACTION/2, SpotTextureAttribute::COLOR);
    
        ImageDrawCircleGradient(&spotTakeImage,
            {static_cast<float>(this->boardGridSize)/2.0f,
             static_cast<float>(this->boardGridSize)/2.0f},
            this->boardGridSize*SpotTextureAttribute::RAD_TAKE_OUTER/2, 
            {0xFF, 0xFF, 0xFF, 0x0},
            WHITE
        );
        ImageAlphaClear(&spotTakeImage, {0x0}, SpotTextureAttribute::RAD_TAKE_INNER);
        ImageColorContrast(&spotTakeImage, 99);
        ImageColorTint(&spotTakeImage, SpotTextureAttribute::COLOR);

        ImageDrawCircleGradient(&checkImage,
             {static_cast<float>(this->boardGridSize)/2.0f,
              static_cast<float>(this->boardGridSize)/2.0f},
             this->boardGridSize/2, 
             OtherTexturesAttribute::CHECK_COLOR, 
             ColorLerp(
                {OtherTexturesAttribute::CHECK_COLOR.r,
                 OtherTexturesAttribute::CHECK_COLOR.g, 
                 OtherTexturesAttribute::CHECK_COLOR.b, 
                 0x0}, 
                OtherTexturesAttribute::CHECK_COLOR,
                OtherTexturesAttribute::CHECK_OPACITY));

        this->movedTexture     = LoadTextureFromImage(movedImage    );  
        this->selectedTexture  = LoadTextureFromImage(selectedImage );  
        this->checkTexture     = LoadTextureFromImage(checkImage    );  
        this->spotTexture      = LoadTextureFromImage(spotImage     );  
        this->promotionTexture = LoadTextureFromImage(promotionImage);
        this->spotTakeTexture  = LoadTextureFromImage(spotTakeImage );
        this->gameOverTexture  = LoadTextureFromImage(gameOverImage );

        UnloadImage(movedImage    );
        UnloadImage(selectedImage );
        UnloadImage(checkImage    );
        UnloadImage(spotImage     );
        UnloadImage(promotionImage);
        UnloadImage(spotTakeImage );
        UnloadImage(gameOverImage );
    }
    public:
    ChessTexture(std::string piecesFilePath, float boardSize)
     :  boardSize(boardSize){

        this->boardGridSize = this->boardSize/8;
        this->boardSize = this->boardGridSize * 8; // lets it be divisible by 8
        _readPiecesImage(piecesFilePath);
        _readBoardImage();
        _createOtherTextures();
        this->isLoaded = true;
    }
    const Texture2D& getPieceTexture(int i) const{
        return this->pieceTextures[i];
    }
    const Texture2D& getPieceTexture(Piece p) const{
        return this->pieceTextures[PiecesAttributes.at(p).textureIndex];
    }
    const Texture2D& getBoardTexture() const{
        return this->boardTexture;
    }
    const Texture2D& getSelectedTexture() const{
        return this->selectedTexture;
    }
    const Texture2D& getMovedTexture() const{
        return this->movedTexture;
    }
    const Texture2D& getCheckTexture() const{
        return this->checkTexture;
    }
    const Texture2D& getSpotTexture() const{
        return this->spotTexture;
    }
    const Texture2D& getSpotTakeTexture() const{
        return this->spotTakeTexture;
    }
    const Texture2D& getPromotionTexture() const{
        return this->promotionTexture;
    }
    const Texture2D& getGameOverTexture() const{
        return this->gameOverTexture;
    }
    const std::array<Texture2D, 12>& getAllPiecesTexture() const{
        return this->pieceTextures;
    }
    const float getGridSize() const{
        return this->boardGridSize;
    }

};