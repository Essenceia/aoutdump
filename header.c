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
			"\tmagic             %06o\n"
			"\ttext size         %06o (%u)\n"
			"\tdata size         %06o (%u)\n"
			"\tbss size          %06o (%u)\n"
			"\tsymbol table size %06o (%u)\n"
			"\tentry point       %06o\n"
			"\tflag              %06o\n"
			"}\n",
			hdr->magic,
			hdr->txt_size, hdr->txt_size,
			hdr->data_size, hdr->data_size,
			hdr->bss_size, hdr->bss_size,
			hdr->syb_table_size, hdr->syb_table_size,
			hdr->entry_pnt,
			hdr->flag			
	);
}
