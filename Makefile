TARGET =  bin/bash
SRC = $(wildcard src/*.c)
OBJ = $(pathsubst src/%.c , obj/%.o, $(SRC))

default: $(TARGET)

clean:
	rm -f obj/*.o $(TARGET)
	rm -f bash

$(TARGET): $(OBJ)
	gcc -o $@ $^

obj/%.o: src/%.c
	gcc -c -o $@ $<