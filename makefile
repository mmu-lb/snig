CC     := gcc
CFLAGS := -Wall -Wextra -g -MMD -MP $(shell pkg-config --cflags raylib)
LDLIBS := $(shell pkg-config --libs raylib) -lm

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
BIN := bin/game

$(BIN): $(OBJ) | bin
	$(CC) $^ -o $@ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

bin build:
	mkdir -p $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf bin build

-include $(OBJ:.o=.d)
.PHONY: run clean
