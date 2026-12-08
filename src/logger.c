#include <stdio.h>

/* Planted bug: user-controlled format string (CWE-134). */
void log_message(const char *msg) {
    printf(msg);
}
