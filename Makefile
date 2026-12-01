TARGET = plotwisth

CC = gcc
CFLAGS = -Wall -Wextra -fsanitize=address -fno-omit-frame-pointer -std=c23 -Wpedantic -ggdb $(shell pkg-config --cflags sdl2 SDL2_ttf SDL2_image) -O2
LIBS = $(shell pkg-config --libs sdl2 SDL2_ttf SDL2_image)

INC = -I./include
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/cache/%.o, $(SRC))

.PHONY: all

all: $(TARGET)

run: all
	./$(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p build/bin
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)


build/cache/%.o: src/%.c
	@mkdir -p build/cache
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	rm -rf build
