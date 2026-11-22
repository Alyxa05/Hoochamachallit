#makefile for DX, the data corruptor
CCOMPILER = gcc
CFLAGS = -std=11 -Wall -Wextra -Werror -pedantic

#variables formatted as
#{varrName} = {folderName or path}
SRC = src
INC = inc
OBJ = obj

TARGETPROGRAM = ../DR/dataCorruptor

SOURCES = $(SRC)/dataCorruptor.c 
HEADERS = $(INC)/dataCorruptor.h ../Common/inc/hooch.h
OBJECTS = $(OBJ)/dataCorruptor.o


$(TARGETPROGRAM): $(OBJECTS)
	$(CCOMPILER) $(CFLAGS) -o $(TARGETPROGRAM) $(OBJECTS)


#compilation of the object files
$(OBJ)/dataCorruptor.o: $(SOURCES) $(HEADERS)
	$(CCOMPILER) $(CFLAGS) -c $(SOURCES) -o $(OBJECTS)


clean:
	rm -f ./obj/*.o 
	rm -f ../DR/dataCorruptor