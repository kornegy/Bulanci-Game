CC = gcc
CFLAGS = -Wall -Wextra -pedantic
LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf

SRC = main.c
EXECUTABLE = main

all: $(EXECUTABLE)

$(EXECUTABLE): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

clean:
	rm -f $(EXECUTABLE)
