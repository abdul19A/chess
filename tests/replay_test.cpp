#include <raylib.h>
#include <fstream>
#include "../automatic.h"
#include "../viewer.h"
#include "../utils/filepathreader.h"
#include "../utils/strfuncs.h"


int main(int argc, char** argv)
{  
    #ifdef DEBUG_MODE
        std::cout << "CURRENT FILE PATH: " << argv[0] << std::endl;
    #endif

    int sz = 300;

    std::string parent_dir = getGameParentDirectory(std::string(argv[0]));
    std::string local_path_to_pgn = "converter/tempStorage/game_0.pgn";
    std::string local_path_to_pieces = DEFAULT_PIECES_PNG;

    const int screenWidth = sz + 20;
    const int screenHeight = sz + 20;


    #ifndef DEBUG_MODE
        SetTraceLogLevel(LOG_WARNING); 
    #endif

    InitWindow(screenWidth, screenHeight, "Chess");

    ChessAutoGame game({10, 10}, sz, parent_dir+local_path_to_pgn, 
                                     DEFAULT_FEN, 
                                     parent_dir+local_path_to_pieces);
    ChessAutoPlayViewer view(game);

    #ifdef DEBUG_MODE
        std::cout << "RUNNING: DEBUG MODE" << std::endl;
    #endif
    int i = 0;
    while (!WindowShouldClose()){

        if (!game.incrementState()){
            i++;
            std::cout << "playing game: " << i << std::endl;
            local_path_to_pgn = "converter/tempStorage/game_" + std::to_string(i) + ".pgn";
            game = ChessAutoGame({10, 10}, sz, parent_dir+local_path_to_pgn, 
                                     DEFAULT_FEN, 
                                     parent_dir+local_path_to_pieces);
            
        };
        continue;
        BeginDrawing();
            ClearBackground({0x0, 0x0, 0x0, 0xFF});
            view.Draw();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}