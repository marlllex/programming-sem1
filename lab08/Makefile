CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude

TARGET = devicedb
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
DEPS = $(wildcard include/*.h)

.PHONY: all debug clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

build/%.o: src/%.c $(DEPS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -DDEBUG -g -O0" all

clean:
	rm -rf build $(TARGET) $(TARGET).exe