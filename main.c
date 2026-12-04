/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#include "types.h" 
#include "magic_header.h" 
#include "magic_symboles.h" 

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h> 

void print_help(char* prg){
	printf("Usage: %s a.out\n\t-h help\n", prg);
}
int main(int argc, char *argv[]){
	i16 help = 0;
	i16 err = 0; 
	char* arg;
	FILE* fptr; 
	header_t* hdr; 

	if (argc != 2) {
		err = 1;
		goto end; 
	} 
			 
	arg = argv[1];

	// check help
	if (strcmp("-h", arg) == 0){
		help = 1; 
		goto end; 
	}

	// check if file exists
	fptr = fopen(arg, "r"); 
	if (!fptr){	
		fprintf(stderr, "Cannot open file %s\n", arg); 
		err = 1;
		goto end; 
	}

	// read hdr
	hdr = read_header(fptr); 
	print_header(hdr);
	print_sym_table(hdr, fptr);

	free(hdr);

end:
	if (help | err) print_help(argv[0]);
	return err; 	
}
