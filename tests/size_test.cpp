#include "../gameplay.h"
#include "../automatic.h"
#include "../viewer.h"

int main(){
    std::cout
    << "ChessGame              : " << sizeof(ChessGame) << '\n' 
    << "ChessGamePlay          : " << sizeof(ChessGamePlay) << '\n' 
    << "ChessAutoGame          : " << sizeof(ChessAutoGame) << '\n' 
    << "ChessPosition          : " << sizeof(ChessPosition) << '\n' 
    << "ChessState             : " << sizeof(ChessState) << '\n' 
    << "ChessTexture           : " << sizeof(ChessTexture) << '\n'
    << "ChessViewer            : " << sizeof(ChessViewer) << '\n'
    << "ChessPlayerInteraction : " << sizeof(ChessPlayerInteraction) << '\n'
    ;
    return 0;
}