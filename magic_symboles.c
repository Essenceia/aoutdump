/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#include "magic_symboles.h" 
#include <assert.h> 

#define SYM_NAME_MAX 32

void print_sym_table(header_t *hdr, FILE* file){
	char name[SYM_NAME_MAX];  	
	sym_table_entry_t n; 
	u16 i, cnt; 
	u16 off = sizeof(header_t) + hdr->txt_size + hdr->data_size + hdr->bss_size;
	// goto start of symbole table
	i16 err;
	cnt = hdr->sym_table_size / sizeof(sym_table_entry_t);

	printf("%07o : symbole table entries = %u {\n", off, cnt);
	
	for(i = 0; i < cnt; i++){
		err = fseek(file, off, SEEK_SET); 
		assert(fread(&n,sizeof(sym_table_entry_t), 1, file));
		// read symbol name
		err = fseek(file, n.name_addr, SEEK_SET); 
		assert(fread(name,SYM_NAME_MAX, 1, file));
		

		printf("%07o : {name  %s\n"
			   "\ttype  %s\n"
			   "\tvalue %06o (%u)}\n",
				off,
				name, 
				decode_symbole_type(n.type),
				n.value, n.value);		 	
		
		off += sizeof(sym_table_entry_t); 
	}
	printf("}\n"); 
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
