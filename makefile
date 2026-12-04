PRG=aoutdump

COMMON=types.h

all: $(PRG) 

%.o: %.c %.h
	cc -c $< -o $@ 

$(PRG): header.o main.c
	cc $^
