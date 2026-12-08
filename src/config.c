#include <stdlib.h>

/* Planted bug: malloc result used without a NULL check (CWE-476). */
char *make_config(size_t n) {
    char *p = malloc(n);
    p[0] = '\0';
    return p;
}
