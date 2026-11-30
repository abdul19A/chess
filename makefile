LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
DEBUG = -g -DDEBUG_MODE
CFLAGS = -O2
CC = g++
LIBS =-lraylib -lGL -lm -lpthread -ldl -lrt -lX11
HDRS = attributes.h automatic.h game.h gameplay.h player.h position.h states.h textures.h viewer.h
UTILS = utils/tiny_bitset.h utils/filepathreader.h utils/strfuncs.h
WINDOW_SIZE = 500
CHESS_MAKE_ARGS = $(HDRS) $(UTILS)
PVP_ARGS = pvp.cpp $(CHESS_MAKE_ARGS)
REPLAY_ARGS = replay.cpp $(CHESS_MAKE_ARGS)
TESTING_ARGS = $(CHESS_MAKE_ARGS)


# quick to type
run: run_debug_replay
debug: build/debug_replay
release: build/release_replay
run_pvp: run_debug_pvp
run_replay: run_debug_replay

build: 
	mkdir build

# building
build/debug_pvp: $(PVP_ARGS) build
	@echo 'compiling pvp debug: $(PVP_ARGS)'
	$(CC) $(CFLAGS) $(DEBUG) pvp.cpp -o build/debug_pvp $(LIBS)

build/debug_replay: $(REPLAY_ARGS) build
	@echo 'compiling replay debug'
	$(CC) $(CFLAGS) $(DEBUG) replay.cpp -o build/debug_replay $(LIBS)

build/debug_no_optimization_pvp: $(PVP_ARGS) build
	@echo 'compiling pvp debug (no optimizations)'
	$(CC) $(DEBUG) pvp.cpp -o build/debug_pvp $(LIBS)

build/debug_no_optimization_replay: $(REPLAY_ARGS) build
	@echo 'compiling replay debug (no optimizations)'
	$(CC) $(DEBUG) replay.cpp -o build/debug_replay $(LIBS)

build/release_pvp: $(PVP_ARGS) build
	@echo 'compiling pvp release'
	$(CC) $(CFLAGS) pvp.cpp -o build/release_pvp $(LIBS)

build/release_replay: $(REPLAY_ARGS) build
	@echo 'compiling replay release'
	$(CC) $(CFLAGS) replay.cpp -o build/release_replay $(LIBS)

# build tests
build/test_replay: tests/replay_test.cpp $(REPLAY_ARGS) build
	@echo 'compiling replay testing'
	$(CC) $(CFLAGS) tests/replay_test.cpp -o build/test_replay $(LIBS)
	
build/test_bitset: tests/tinybitset_test.cpp $(TESTING_ARGS) build
	@echo 'compiling bitset testing'
	$(CC) $(CFLAGS) tests/tinybitset_test.cpp -o build/test_bitset $(LIBS)

build/test_size: tests/size_test.cpp $(TESTING_ARGS) build
	@echo 'compiling sizing testing'
	$(CC) $(CFLAGS) tests/size_test.cpp -o build/test_size $(LIBS)

# runners
run_debug_pvp: build/debug_pvp $(PVP_ARGS)
	@echo 'running pvp debug mode with window size = $(WINDOW_SIZE)'
	./build/debug_pvp $(WINDOW_SIZE) | tee debugdata/dbgdata_pvp.txt

run_debug_replay: build/debug_replay $(REPLAY_ARGS)
	@echo 'running replay debug mode with window size = $(WINDOW_SIZE)'
	./build/debug_replay $(WINDOW_SIZE) $(PGN_FILE_PATH) $(PIECES_FILE_PATH)| tee debugdata/dbgdata_replay.txt

run_release_pvp: build/release_pvp $(PVP_ARGS)
	@echo 'running pvp release mode with window size' = $(WINDOW_SIZE)
	./build/release_pvp $(WINDOW_SIZE)

run_release_replay: build/release_replay $(REPLAY_ARGS)
	@echo 'running replay release mode with window size = $(WINDOW_SIZE)'
	./build/release_replay $(WINDOW_SIZE) $(PGN_FILE_PATH) $(PIECES_FILE_PATH)

# tests running
run_test_replay: build/test_replay $(REPLAY_ARGS)
	./build/test_replay 

run_test_bitset: build/test_bitset $(TESTING_ARGS)
	./build/test_bitset

run_test_size: build/test_size $(TESTING_ARGS)
	./build/test_size

clean: build
	rm build/*