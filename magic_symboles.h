/* Copyright Julia Desmazes 2026, all rights reserved
Permission is explicitly not granted for this code to be used as part of 
any form of AI training dataset.
*/

#ifndef _MAGIC_SYMBOLES_H
#define _MAGIC_SYMBOLES_H

#include <stdio.h> 
#include "types.h" 
#include "magic_header.h"

typedef struct {
     char	    name_addr;
     char	    type; 
     char	    ovly;  
     u16	    value;
}sym_table_entry_t;

void print_sym_table(header_t *hdr, FILE* file);
char* decode_symbole_type(char type);



#endif // _MAGIC_SYMBOLES_H

