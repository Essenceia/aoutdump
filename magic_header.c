/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#include "magic_header.h"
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
	printf("%07o : header{\n"
			"\tmagic             %06o (%s)\n"
			"\ttext size         %06o (%u)\n"
			"\tdata size         %06o (%u)\n"
			"\tbss size          %06o (%u)\n"
			"\tsymbol table size %06o (%u)\n"
			"\tentry point       %06o\n"
			"\tflag              %06o\n"
			"}\n",
			0,
			hdr->magic, decode_magic(hdr->magic),
			hdr->txt_size, hdr->txt_size,
			hdr->data_size, hdr->data_size,
			hdr->bss_size, hdr->bss_size,
			hdr->sym_table_size, hdr->sym_table_size,
			hdr->entry_pnt,
			hdr->flag			
	);
}

#define  A_MAGIC1	    0407	  /* normal */
#define  A_MAGIC2	    0410	  /* read-only text */
#define  A_MAGIC3	    0411	  /* separated I&D */
#define  A_MAGIC4	    0405	  /* overlay */
#define  A_MAGIC5	    0430	  /* auto-overlay (nonseparate) */
#define  A_MAGIC6	    0431	  /* auto-overlay (separate) */
char* decode_magic(i16 magic){
	switch(magic){
		case A_MAGIC1: return "normal"; 
		case A_MAGIC2: return "read-only text"; 
		case A_MAGIC3: return "separated I&D"; 
		case A_MAGIC4: return "overlay"; 
		case A_MAGIC5: return "auto-overlay (nonseparate)"; 
		case A_MAGIC6: return "auto-overlay (separate)"; 
		default: return "unknown";
	}
}
