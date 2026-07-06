#include <stdlib.h>

#include "memory.h"

/*
NOTE: Return NULL when:
    * size >= LAST_ADDRESS
*/
memory* initm(
    size_t size
) {
    if (size >= LAST_ADDRESS) return NULL;

    memory* m = malloc(sizeof(memory));
    if (!m) return NULL; // NOTE: We should make a proper logging system, right ?
    m->data = malloc(sizeof(BYTE)*size);
    m->size = size;
    return m;
}

void freem(
    memory* mem
) {
    if (mem) {
        free(mem->data);
        free(mem);
    }
}

IO_RET writem(
    memory* mem,
    ADDRESS at,
    BYTE* buffer,
    size_t buffer_size
) {
    IO_Flags f = IO_NONE;
    if (!mem) f |= IO_INVALID_MEM;
    if (!buffer) f |= IO_INVALID_BUFFER;
    if (mem->size <= at + buffer_size) f |= IO_OVERFLOW;
    if (f) return f;
    // (void)buffer;

    for (size_t i = 0; i < buffer_size; ++i)
        mem->data[at + i] = buffer[i];
    
    return f;
}

IO_RET readm(
    memory* mem,
    ADDRESS at,
    BYTE* buffer,
    size_t buffer_size
) {
    IO_Flags f = IO_NONE;
    if (!mem) f |= IO_INVALID_MEM;
    // if (!buffer) f |= IO_INVALID_BUFFER;
    if (mem->size <= at + buffer_size) f |= IO_OVERFLOW;
    if (f) return f;
    (void)buffer;

    for (size_t i = 0; i < buffer_size; ++i)
        buffer[i] = mem->data[at + i];
    
    return f;
}
