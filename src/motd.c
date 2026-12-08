#include <stdio.h>
#include <string.h>

/* Planted bug: this copy ALWAYS overflows (47 bytes into 16), so it can be proven unsafe. */
void motd(void) {
    char buf[16];
    strcpy(buf, "This message is far too long for sixteen bytes");
    printf("%s\n", buf);
}
