/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#include "header.h" 
#include <stdlib.h> 

header_t * read_header(FILE *aout_file){
	header_t *hdr; 
	// position file ptr at the begining of the file, in case we call read_header 
	// multiple times
	rewind(aout_file); 

	hdr = malloc(sizeof(header_t)); 
	fread(hdr, sizeof(header_t), 1, aout_file); 
	return hdr;	
}

void print_header(header_t* hdr){
	printf("header{\n"
			"\tmagic %07o\n"
			"}\n"
			, hdr->magic);
}
