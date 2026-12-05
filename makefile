PRG=aoutdump
CC=cc -g
COMMON=types.h

all: $(PRG) 

%.o: %.c %.h
	$(CC) -c $< -o $@  

$(PRG): magic_header.o magic_symboles.o main.c
	$(CC) $^ -o $@

test: $(PRG)
	./$(PRG) test/loop
.PHONY: test

clean: 
	rm -f ./*.o
	rm -f $(PRG)
.PHONY:clean
