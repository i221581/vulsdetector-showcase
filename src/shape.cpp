#include <cstdio>
#include <cstring>

// C++ file: the tool scans it, but its proofs are scoped to C, so expect an honest 'unresolved'.
class Label {
    char text[8];

public:
    explicit Label(const char *name) {
        strcpy(text, name);
    }

    void print() const {
        std::printf("%s\n", text);
    }
};
