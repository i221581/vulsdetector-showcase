#include <stdio.h>

/* Planted bug (added in a pull request): sprintf into a 32-byte buffer
   with a caller-supplied directory name of any length (CWE-120). */
void open_config(const char *dir) {
    char path[32];
    sprintf(path, "%s/config.ini", dir);
    printf("Opening %s\n", path);
}
