# Chess

A chess game viewer/player written in C++ using [raylib](https://www.raylib.com/).

<img width="500" height="500" alt="image" src="https://github.com/user-attachments/assets/7c6ea802-b8f3-4aa8-aef0-67e0159f9752" />

## Showcase Video
[![ChessShowcaseVideo](https://img.youtube.com/vi/z0-S35afrZY/0.jpg)](https://www.youtube.com/watch?v=z0-S35afrZY)


## Features

- A chess board with piece sprites
- Legal move validation, including filtering out moves that leave your own king in check
- Check and checkmate detection
- Special moves: castling, en passant, and pawn promotion
- Positions can be loaded from [FEN](https://en.wikipedia.org/wiki/Forsyth%E2%80%93Edwards_Notation) strings, which makes it easy to test edge cases
- Can evaluate [PGN](https://www.chess.com/terms/chess-pgn) files and convert them to a proper/readable format.
- From PGN files, you can iterate through the game

## Requirements

- Linux with X11 and OpenGL (the makefile links `-lGL` and `-lX11`)
- `g++` and `make`
- [raylib](https://github.com/raysan5/raylib) built and installed so that `-lraylib` resolves

## Different Modes

This project is seperated into two distinct modes for use:
- PVP Mode: A shared board can be used in which a game can be played
- Replay Mode: Using keyboard arrows, can iterate through a game (uploaded through PGN)

## Building and Running

Executables are placed in the `build/` folder. Run them from the project root so the game can find the `resources/` folder.


| Build Command | What it does |
| --- | --- |
| `make build/release_pvp` | Builds a binary for PVP mode |
| `make build/debug_pvp` | Builds a binary with debug symbols for PVP mode |
| `make build/release_replay` | Builds a binary for replay mode |
| `make build/debug_replay` | Builds a binary with debug symbols for replay mode |
| `make build/debug_no_optimization_pvp` | Builds a binary with debug symbols for PVP mode without optimization (for gdb debugging)|
| `make build/debug_no_optimization_replay` | Builds a binary with debug symbols for replay mode without optimization (for gdb debugging)|
| `make build/test_replay` | Builds test for Large PGN data on replay mode|
| `make build/test_bitset` | Builds test for `tiny_bitset.h` utility file|
| `make build/test_size` | Build test for sizes of different data for the project (in bytes)|
| `make clean` | removes all contents in `build/` directory |
---
#### Each build has its own run command as well:
- `run_debug_pvp`
- `run_debug_replay`
- `run_release_pvp`
- `run_release_replay`
- `run_test_replay`
- `run_test_bitset`
- `run_test_size`


These all create a build if one is not created already.

#### Also you can optionally use arguments when running for each mode
| Mode | Argument |
| --- | --- |
|PVP | `WINDOW_SIZE`|
|PVP | `WINDOW_SIZE` `PGN_FILE_PATH` `PIECES_FILE_PATH`|

#### Example:
```bash
make run_debug_replay WINDOW_SIZE=500 PGN_FILE_PATH=someDir/path.pgn PIECES_FILE_PATH=resources/myown.png
```
## Playing different Positions

First, a FEN string is passed to the `ChessGamePlay` constructor in `pvp.cpp`. To test a specific situation, change that string to your preffered FEN. Also, there are numerous FEN strings that are in `resources/FENstrings.txt` to test out.


```cpp
ChessGamePlay game({100, 100}, 600, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
```

## Viewing different Games

A PGN is required to view a certain game, the default is placed under `pgndata/` directory, if you want to use a different one, you may pass it as an argument when running `replay.cpp`.
```cpp
ChessAutoGame game({100, 100}, 600, passed_as_arg_pgn_path);
```

## Project Structure

```
.
├── attributes.h # holds shared items
├── automatic.h  # automatic game player
├── game.h       # ChessGame class
├── gameplay.h   # player based ChessGame
├── player.h     # player interactions 
├── position.h   # Class to iterate to next pos
├── pvp.cpp      # Window setup and loop for pvp mode
├── replay.cpp   # same but for replay mode
├── sounds.h     # future sounds
├── states.h     # Chess picture-like state
├── textures.h   # texture generator
├── viewer.h     # shows the current game
├── resources/
│   ├── chesspieces.png   # Piece sprite sheet
│   ├──  FENstrings.txt   # Sample FEN positions
|   └──  # other sound files for future use
├── tests/
│   ├── replay_test.cpp  
│   ├── size_test.cpp 
|   └── tinybitset_test.cpp
├── pgndata/
│   ├── downloaded/       # extacted zip files to convert 
|   └── default.pgn         
├── debugdata/            # logs for debugging
├── converter/            # used to convert to readable PGN
│   ├── converter.cpp     
|   └── makefile          # just for converter
├── build/              
├── .vscode/              # used to launch and execute
│   ├── launch.json
|   └── tasks.json
├── makefile
└── idea.txt    # file for future plans and guidance
```

## Credits and Acknowledgments

- **Library:** [raylib](https://www.raylib.com/) by Ramon Santamaria (@raysan5), licensed under the zlib/libpng license.
- **Piece sprites:** `resources/chesspieces.png` is from [HiClipart](https://www.hiclipart.com/free-transparent-background-png-clipart-qnbrg), an open community for sharing PNG images. HiClipart states that its images are for non-commercial use only and require no attribution. The original author is not identified.

## License

The source code is licensed under the MIT License. See `LICENSE` for details.

The piece sprites (`resources/chesspieces.png`) are not covered by this license. They are limited to non-commercial use, as described in the credits above. So this project may be used commercially, however you must use a different sprite.
