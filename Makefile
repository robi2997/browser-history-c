CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

SRC = tema1.c
HDR = tema1.h
EXE = tema1

build: $(EXE)

$(EXE): $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o $(EXE)

run: build
	./$(EXE)

clean:
	rm -f $(EXE)

