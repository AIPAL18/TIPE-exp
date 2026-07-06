#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "display.h"

void centerText(
    char *text, 
    const size_t fieldWidth
) {
    size_t width = fieldWidth;
    if (strlen(text) > fieldWidth) width = strlen(text);

    int r_padlen, l_padlen;
    r_padlen = l_padlen = (int)((width - strlen(text)) / 2);
    if ((strlen(text) + width) % 2 == 1) l_padlen += 1;
    printf("%*s%s%*s", l_padlen, "", text, r_padlen, "");
}

size_t padding(
    const size_t len, 
    const size_t width
) {
    return ((width) - ((len) % (width))) % (width);
}

void printr_generic(
    BYTE** mem, 
    const size_t mem_len, 
    const char* name,
    const size_t element_per_line,
    const size_t address_size
) {
    // ┌ ┐ └ ┘ │ ─ ┼ ┴ ┬ ┤ ├
    // 10 + 1 + (element_per_line * 3)
    size_t inside_width = (element_per_line * 3) + address_size + 4;

    // address format
    char fmt[32];
    snprintf(fmt, sizeof(fmt), "\n│0x%%0%zuX│" , address_size); 
    
    // Header
    printf("┌");
    for (size_t i = 0; i < address_size + 4 + element_per_line * 3; ++i) printf("─");
    printf("┐\n│");
    char buffer[55];
    if (!snprintf(buffer, 55, "%s: %-16p - %04u bytes", name, (void*)mem, (unsigned int)mem_len)) return;
    centerText(buffer, inside_width);
    printf("│\n├");
    for (size_t i = 0; i < address_size + 2; ++i) printf("─");
    printf("┬");
    for (size_t i = 0; i < 1 + element_per_line * 3; ++i) printf("─");
    printf("┤\n│");
    for (size_t i = 0; i < address_size+2; ++i) printf(" "); 
    printf("│");
    for (ADDRESS address = 0; address < element_per_line; ++address)
    {
        printf(" %02X", address);
    }
    printf(" │\n├");
    for (size_t i = 0; i < address_size + 2; ++i) printf("─");
    printf("┼");
    for (size_t i = 0; i < 1 + element_per_line * 3; ++i) printf("─");
    printf("┤");

    // Body
    for (ADDRESS address = 0; address < mem_len; ++address)
    {
        if (address % element_per_line == 0) printf(fmt, address);
        printf(" %02x", (*mem)[address]);
        if (address % element_per_line == (element_per_line - 1) && (address + 1) < mem_len) printf(" │");
    }

    for (size_t i = 0; i < padding(mem_len, element_per_line); ++i)
    {
        printf(" ──");
    }

    // footer
    printf(" │\n└");
    for (size_t i = 0; i < address_size + 2; ++i) printf("─");
    printf("┴");
    for (size_t i = 0; i < 1 + element_per_line * 3; ++i) printf("─");
    printf("┘\n\n");
    fflush(stdout);
}


void printr_memory(
    memory *mem
) {
    printr_generic(&mem->data, mem->size, "Memory", 0x10, 0x8);
}

void printr_bytes(
    BYTE (*buffer)[], 
    const size_t buffer_length
) {
    BYTE *buf = *buffer;
    printr_generic(&buf, buffer_length, "Buffer", 0x10, 0x4);
}
