#include <raylib.h>
#include <fstream>
#include "automatic.h"
#include "viewer.h"
#include "utils/filepathreader.h"
#include "utils/strfuncs.h"


int main(int argc, char** argv)
{  
    #ifdef DEBUG_MODE
        std::cout << "CURRENT FILE PATH: " << argv[0] << std::endl;
    #endif

    int sz = 300;

    std::string parent_dir = getGameParentDirectory(std::string(argv[0]));
    std::string local_path_to_pgn = "pgndata/default.txt";
    std::string local_path_to_pieces = DEFAULT_PIECES_PNG;

    for (int i = 1; i < argc; i++){
        std::string curArg = argv[i];
        if (isNumeric(curArg)){
            sz = std::stoi(curArg);
        }
        else if (isPostfixed(curArg, ".txt") && isPrefixed(curArg, "pgndata/")){
            local_path_to_pgn = curArg;
        }
        else if (isPostfixed(curArg, ".png") && isPrefixed(curArg, "resources/")){
            local_path_to_pieces = DEFAULT_PIECES_PNG;
        }
        else {
            std::cout << "Unknown argument: " << curArg << std::endl;
        }
    }

    const int screenWidth = sz + 20;
    const int screenHeight = sz + 20;


    #ifndef DEBUG_MODE
        SetTraceLogLevel(LOG_WARNING); 
    #endif

    InitWindow(screenWidth, screenHeight, "Chess");
    SetTargetFPS(60);

    ChessAutoGame game({10, 10}, sz, parent_dir+local_path_to_pgn, 
                                     DEFAULT_FEN, 
                                     parent_dir+local_path_to_pieces);
    ChessAutoPlayViewer view(game);

    #ifdef DEBUG_MODE
        std::cout << "RUNNING: DEBUG MODE" << std::endl;
    #endif

    while (!WindowShouldClose()){
        game.update();
        BeginDrawing();
            ClearBackground({0x0, 0x0, 0x0, 0xFF});
            view.Draw();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}