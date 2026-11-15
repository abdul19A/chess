LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
DEBUG = -g -DDEBUG_MODE
CFLAGS = -O2
CC = g++
LIBS =-lraylib -lGL -lm -lpthread -ldl -lrt -lX11
SRCS = main.cpp
HDRS = game.h states.h textures.h attributes.h player.h position.h viewer.h 
UTILS = utils/tiny_bitset.h utils/filepathreader.h
WINDOW_SIZE = 500

CHESS_MAKE_ARGS = main.cpp $(HDRS) build $(UTILS)
TESTING_ARGS = 
debug: build/debug
release: build/release
debug_no_optimization: build/debug_no_optimization

build:
	mkdir build

build/debug: $(CHESS_MAKE_ARGS)
	@echo 'compiling debug'
	$(CC) $(CFLAGS) $(DEBUG) main.cpp -o build/debug $(LIBS)

build/debug_no_optimization: $(CHESS_MAKE_ARGS)
	@echo 'compiling debug (no optimizations)'
	$(CC) $(DEBUG) main.cpp -o build/debug $(LIBS)

build/release: $(CHESS_MAKE_ARGS)
	@echo 'compiling release'
	$(CC) $(CFLAGS) main.cpp -o build/release $(LIBS)

build/test: testing.cpp $(HDRS) build tiny_bitset.h
	@echo 'compiling testing'
	$(CC) $(CFLAGS) testing.cpp -o build/test $(LIBS)

run: run_debug

run_debug: build/debug main.cpp $(HDRS)
	@echo 'running debug mode with window size = $(WINDOW_SIZE)'
	./build/debug $(WINDOW_SIZE) | tee debugdata/dbgdata.txt

run_release: build/release main.cpp $(HDRS)
	@echo 'running release mode with window size' = $(WINDOW_SIZE)
	./build/release $(WINDOW_SIZE)

run_test: build/test testing.cpp $(HDRS)
	./build/test

clean: build
	rm build/*