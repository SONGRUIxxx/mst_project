CC = gcc
CFLAGS = -O2 -Wall -Iinclude
SRC = src/main.c src/graph.c src/mst.c
OBJ = build/main.o build/graph.o build/mst.o

all: build build/mst.exe

build:
	@if not exist build mkdir build

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

build/mst.exe: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

clean:
	del /Q build\*.o build\mst.exe 2>NUL || rm -f build/*.o build/mst.exe
