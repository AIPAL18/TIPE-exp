#include <stdio.h>
#include "memory.h"
#include "display.h"

// https://en.wikipedia.org/wiki/Virtual_memory

int main(void) {
    memory* m = initm(50);

    BYTE message[] = {'H', 'e', 'l', 'l', 'o'};
    writem(m, 0, message, 5);
    BYTE out[5];
    readm(m, 0, out, 5);
    for (int i = 0; i < 5; ++i) printf("%c", out[i]);
    printf("\n");
    
    printr_bytes(&message, 5);
    printr_memory(m);
    
    freem(m);
    return 0;
}
