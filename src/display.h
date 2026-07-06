#ifndef _DISPLAY_DECLARATION
#define _DISPLAY_DECLARATION

// NOTE: from https://github.com/aipal18/memory-manager
#include "memory.h"

// Raw print
void printr_generic(
    BYTE** mem, 
    const size_t mem_len, 
    const char* name, 
    const size_t element_per_line,
    const size_t address_size
);
void printr_memory(
    memory *mem
);
void printr_bytes(
    BYTE (*buffer)[], 
    const size_t buffer_length
);

#endif // _DISPLAY_DECLARATION
