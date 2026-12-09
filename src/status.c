#include <string.h>
#include "../include/state.h"

/* Planted bug: the buffer is declared in another file, include/state.h. */
void report_failure(void) {
    strcpy(g_status, "connection lost");
}
