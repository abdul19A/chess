#include <raylib.h>
#include <fstream>
#include "gameplay.h"
#include "viewer.h"
#include "utils/filepathreader.h"

int main(int argc, char** argv)
{  
    #ifdef DEBUG_MODE
        std::cout << "CURRENT FILE PATH: " << argv[0] << std::endl;
    #endif

    int sz = 300;
    if (argc > 1) 
        sz = std::stoi(argv[1]);
    const int screenWidth = sz + 20;
    const int screenHeight = sz + 20;

    std::string parent_dir = getGameParentDirectory(std::string(argv[0]));
    
    #ifndef DEBUG_MODE
        SetTraceLogLevel(LOG_WARNING); 
    #endif

    InitWindow(screenWidth, screenHeight, "Chess");
    SetTargetFPS(60);

    ChessGamePlay game({10, 10}, sz, DEFAULT_FEN, parent_dir+DEFAULT_PIECES_PNG);
    ChessPlayViewer view(game);
    

    #ifdef DEBUG_MODE
        std::cout << "RUNNING: DEBUG MODE" << std::endl;
    #else
        std::cout << "RUNNING: RELEASE MODE" << std::endl;
    #endif

    while (!WindowShouldClose()){
        game.update();
        BeginDrawing();
            ClearBackground({0x0, 0x0, 0x0, 0xFF});
            view.Draw();
        EndDrawing();
    }
    #ifdef DEBUG_MODE
        std::cout << "size of ChessGame object: " << sizeof(game) << std::endl;
    #endif
    CloseWindow();

    std::ofstream pgnLogFile(DEFAULT_PGN_LOG_FOLDER+"log.txt");
    pgnLogFile << game.getPGN();
    pgnLogFile.close();
    
    return 0;
}