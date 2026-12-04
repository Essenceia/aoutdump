PRG=aoutdump

COMMON=types.h

all: $(PRG) 

%.o: %.c %.h
	cc -c $< -o $@  

$(PRG): magic_header.o magic_symboles.o main.c
	cc $^ -o $@

test: $(PRG)
	./$(PRG) test/a.out
.PHONY: test
