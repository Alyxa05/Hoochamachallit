CC = gcc
CFLAGS = -Wall -Wextra -I../Common/inc -Iinc

TARGET = bin/datacreator
SRC = src/dataCreator.c src/rand.c
OBJ = obj/dataCreator.o obj/rand.o

all: $(TARGET)

$(TARGET): $(OBJ)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

obj/dataCreator.o: src/dataCreator.c src/dc_helpers.c inc/DC.h ../Common/inc/hooch.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c -o $@ src/dataCreator.c

obj/rand.o: src/rand.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c -o $@ src/rand.c

clean:
	rm -rf obj bin

.PHONY: all clean