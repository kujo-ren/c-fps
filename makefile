CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Iinclude
LDFLAGS = -Llib -lraylib -lopengl32 -lgdi32 -lwinmm

TARGET = build/app.exe
SRC = src/main.c

all:
	@if not exist build mkdir build
	$(CC) $(SRC) -o $(TARGET) $(CFLAGS) $(LDFLAGS)

clean:
	@if exist build rmdir /s /q build
