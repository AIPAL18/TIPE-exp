#ifndef _MEMORY_DECLARATION
#define _MEMORY_DECLARATION

// Tank you: https://x.com/vkrajacic/status/1749816169736073295?s=20

#include <stdint.h>
#include <uchar.h>
#include <stdbool.h>
#include <limits.h>

#define ADDRESS char32_t
#define LAST_ADDRESS UINT32_MAX
#define BYTE char8_t

// Not intended to be modified
#define IO_RET uint8_t

typedef struct
{
    BYTE* data;
    size_t size;  // sizeof(data)/sizeof(BYTE)
} memory;

/* https://en.wikipedia.org/wiki/Bit_field

*/
typedef enum : IO_RET {
    IO_NONE             = 0,        // everything is ok

    IO_INVALID_MEM      = 1 << 0,   // mem == NULL
    IO_INVALID_BUFFER   = 1 << 1,   // buffer == NULL

    IO_OVERFLOW         = 1 << 2    // mem->size <= at + buffer_size
} IO_Flags;

/*
ctor/dtor
*/

memory* initm(
    size_t size
);

void freem(
    memory* mem
);

/*
Transformers
*/

IO_RET writem(
    memory* mem,
    ADDRESS at,
    BYTE* buffer,
    size_t buffer_size
);

IO_RET readm(
    memory* mem,
    ADDRESS at,
    BYTE* buffer,
    size_t buffer_size
);

#endif // _MEMORY_DECLARATION
