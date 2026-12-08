#include <stdlib.h>

void greet(const char *name);
void banner(void);
void motd(void);
void open_config(const char *dir);
void log_message(const char *msg);
char *make_config(size_t n);

int main(int argc, char **argv) {
    if (argc > 1) {
        greet(argv[1]);
        open_config(argv[1]);
    }
    banner();
    if (argc > 3) {
        motd();
    }
    log_message(argc > 2 ? argv[2] : "hello\n");
    free(make_config(64));
    return 0;
}
