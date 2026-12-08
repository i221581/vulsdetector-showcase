#include <stdio.h>
#include <string.h>

/* Planted bug: unbounded strcpy into a 16-byte buffer (CWE-120). */
void greet(const char *name) {
    char buf[16];
    strcpy(buf, name);
    printf("Hello, %s\n", buf);
}
