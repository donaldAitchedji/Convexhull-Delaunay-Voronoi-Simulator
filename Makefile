CC      = gcc
CFLAGS  = -g -MMD -MP $(shell pkg-config --cflags sdl3 sdl3-image sdl3-ttf)
LDLIBS  = $(shell pkg-config --libs sdl3 sdl3-image sdl3-ttf) -lm

SRC = main.c $(shell find src -name "*.c")
OBJ = $(SRC:%.c=build/%.o)
BIN = run_files/linux/main

all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(OBJ) $(LDLIBS) -o $@

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(BIN)

clean:
	rm -rf build $(BIN)

-include $(OBJ:.o=.d)
.PHONY: all run clean
