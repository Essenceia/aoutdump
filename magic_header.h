/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#ifndef _MAGIC_HEADER_H 
#define _MAGIC_HEADER_H 

#include "types.h" 
#include <stdio.h> 
// a.out header
typedef struct {
	i16 magic; 
	u16 txt_size; 
	u16 data_size; 
	u16 bss_size; 
	u16 sym_table_size; 
	u16 entry_pnt; 
	u16 unused; 
	u16 flag;
}header_t;

header_t * read_header(FILE *aout_file);  
void print_header(header_t* hdr);
char* decode_magic(i16 magic);

#endif // _MAGIC_HEADER_H 
 
