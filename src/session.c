/*
 * session.c - a small session service for the showcase.
 *
 * Two planted bugs sit far from the declarations they depend on, so the
 * proof trail has to walk the file to justify each verdict:
 *   - g_banner (declared near the top) is overfilled in session_start().
 *   - the 16-byte note allocated at the start of session_open() is
 *     overfilled near the end of the same function.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Banner shown when the service starts. Declared here, written much later. */
static char g_banner[24];

#define MAX_SESSIONS 4
#define IDLE_LIMIT_SECONDS 300

enum session_state {
    SESSION_FREE,
    SESSION_OPEN,
    SESSION_IDLE,
    SESSION_CLOSED
};

struct session {
    int id;
    enum session_state state;
    long last_seen;
};

static struct session g_sessions[MAX_SESSIONS];
static int g_open_count;

static const char *state_name(enum session_state state) {
    switch (state) {
    case SESSION_FREE:
        return "free";
    case SESSION_OPEN:
        return "open";
    case SESSION_IDLE:
        return "idle";
    case SESSION_CLOSED:
        return "closed";
    }
    return "unknown";
}

static int find_free_slot(void) {
    int slot = 0;
    while (slot < MAX_SESSIONS) {
        if (g_sessions[slot].state == SESSION_FREE) {
            return slot;
        }
        slot = slot + 1;
    }
    return -1;
}

static int is_idle(const struct session *s, long now) {
    if (s->state != SESSION_OPEN) {
        return 0;
    }
    return now - s->last_seen > IDLE_LIMIT_SECONDS;
}

static void print_session(const struct session *s) {
    printf("session %d is %s\n", s->id, state_name(s->state));
}

int session_open(int id, long now) {
    char *note = malloc(16); /* the welcome note: 16 bytes */
    if (note == NULL) {
        return -1;
    }

    int slot = find_free_slot();
    if (slot < 0) {
        free(note);
        return -1;
    }

    struct session *s = &g_sessions[slot];
    s->id = id;
    s->state = SESSION_OPEN;
    s->last_seen = now;
    g_open_count = g_open_count + 1;

    if (g_open_count == MAX_SESSIONS) {
        printf("session table is now full\n");
    }

    /* Planted bug: 34 bytes into the 16-byte allocation above. */
    strcpy(note, "platform-team-on-call@example.org");
    printf("%s\n", note);
    free(note);
    print_session(s);
    return slot;
}

void session_sweep(long now) {
    for (int slot = 0; slot < MAX_SESSIONS; slot++) {
        struct session *s = &g_sessions[slot];
        if (is_idle(s, now)) {
            s->state = SESSION_IDLE;
            print_session(s);
        }
    }
}

void session_close(int slot) {
    if (slot < 0 || slot >= MAX_SESSIONS) {
        return;
    }
    struct session *s = &g_sessions[slot];
    if (s->state == SESSION_FREE) {
        return;
    }
    s->state = SESSION_FREE;
    g_open_count = g_open_count - 1;
}

int session_count(void) {
    return g_open_count;
}

void session_start(void) {
    g_open_count = 0;
    for (int slot = 0; slot < MAX_SESSIONS; slot++) {
        g_sessions[slot].state = SESSION_FREE;
    }

    /* Planted bug: 46 bytes into g_banner, declared 24 bytes near the top. */
    strcpy(g_banner, "Session service started for the platform team");
    printf("%s\n", g_banner);
}
