CC = clang
CFLAGS = -g -O0 -Wall -Wextra -fsanitize=address,undefined
SDL_CFLAGS = $(shell pkg-config --cflags sdl3)
SDL_LIBS = $(shell pkg-config --libs sdl3)

TARGET = graphics_engine
SRC = src/main.c src/palette.c src/graphics.c src/rooms/bedroom.c src/sprite.c src/player.c src/collision.c src/font.c src/prompt.c src/parser.c
HEADERS = $(wildcard src/*.h)
PARSER_TEST = build/parser_test

.PHONY: all run run-wayland test clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SRC) -o $(TARGET) $(SDL_LIBS)

run: $(TARGET)
	SDL_VIDEO_DRIVER=x11 ./$(TARGET)

run-wayland: $(TARGET)
	SDL_VIDEO_DRIVER=wayland ./$(TARGET)

test: $(PARSER_TEST)
	./$(PARSER_TEST)

$(PARSER_TEST): tests/parser_test.c src/parser.c src/parser.h
	mkdir -p build
	$(CC) $(CFLAGS) -Isrc tests/parser_test.c src/parser.c -o $(PARSER_TEST)

clean:
	rm -f $(TARGET) $(PARSER_TEST)
