# NOTE @lutherhitsory: Don't rename 'ptw' never again!
TARGET 	= ptw
CC	= gcc

CFLAGS 	= -Wall -Wextra $(shell pkg-config --cflags sdl2 SDL2_image SDL2_ttf)
LIBS	= $(shell pkg-config --libs sdl2 SDL2_image SDL2_ttf)

SRC 	= $(wildcard src/*.c)
OBJ	= $(patsubst src/%.c, build/%.o, $(SRC))


.PHONY: all

all: $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -rf build


$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -I./include -o $@ -c $^ $(LIBS)
