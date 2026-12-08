#include <stdio.h>
#include <string.h>

/* Looks like the same bug, but the string always fits: a sound analyser can prove this one safe. */
void banner(void) {
    char buf[32];
    strcpy(buf, "Welcome!");
    printf("%s\n", buf);
}
