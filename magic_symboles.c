/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#include "magic_symboles.h" 
#include <assert.h> 

void print_sym_table(header_t *hdr, FILE* file){
	sym_table_entry_t n; 
	u16 i, cnt; 
	u16 t_off = sizeof(header_t) + hdr->txt_size + hdr->data_size + hdr->bss_size;
	// goto start of symbole table
	i16 err = fseek(file, t_off, SEEK_SET); 
	assert(err == 0); 
	cnt = hdr->sym_table_size / sizeof(sym_table_entry_t);

	printf("symbole table{\n");

	for(i = 0; i < cnt; i++){
		err = fread(&n,sizeof(sym_table_entry_t), 1, file);
		assert(err == 0); 
		printf("\t{name  %s\n"
			   "\t type  %s\n"
			   "\t value %06o (%u)}\n",
				n.name, 
				decode_symbole_type(n.type),
				n.value, n.value);		 	
	}
};

#define  N_UNDF	    0x0        /* undefined */
#define  N_ABS	    0x1        /* absolute */
#define  N_TEXT	    0x2        /* text symbol */
#define  N_DATA	    0x3        /* data symbol */
#define  N_BSS	    0x4        /* bss symbol */
#define  N_REG	    0x14       /* register name */
#define  N_FN	    0x1f       /* file name symbol */

char* decode_symbole_type(char type){
	switch(type){
		case N_UNDF: return "undefined external";
		case N_ABS:  return "absolute";
		case N_TEXT: return "text";
		case N_DATA: return "data";
		case N_BSS:  return "bss";
		case N_REG:  return "register name";
		case N_FN:   return "file name";
		default:     return "unknown";
	}
}
