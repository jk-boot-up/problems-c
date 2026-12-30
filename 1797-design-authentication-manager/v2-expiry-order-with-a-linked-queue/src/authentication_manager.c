#include "authentication_manager.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

typedef struct Entry Entry;
struct Entry {
    Entry *next;
    char *id;
    int expiry;
};

struct AuthenticationManager {
    int time_to_live;
    StrMap expiry;       /* id -> current time of expiry, without expired tokens */
    Entry *first, *last; /* the queue */
};

AuthenticationManager *authentication_manager_create(int time_to_live) {
    AuthenticationManager *m = xcalloc(1, sizeof *m);
    m->time_to_live = time_to_live;
    return m;
}

void authentication_manager_generate(AuthenticationManager *m, const char *token_id, int current_time) {
    Entry *e = xmalloc(sizeof *e);
    *e = (Entry){NULL, copy_str(token_id), current_time + m->time_to_live};
    if (m->first) m->last->next = e; else m->first = e;
    m->last = e;
    smap_put(&m->expiry, token_id, e->expiry);
}

static void drop_first(AuthenticationManager *m) {
    Entry *e = m->first;
    m->first = e->next;
    free(e->id);
    free(e);
}

/* Removes all tokens that have expired by now. */
static void expire(AuthenticationManager *m, int now) {
    while (m->first && m->first->expiry <= now) {
        if (smap_get(&m->expiry, m->first->id, 0) == m->first->expiry) smap_remove(&m->expiry, m->first->id);
        drop_first(m);
    }
}

void authentication_manager_renew(AuthenticationManager *m, const char *token_id, int current_time) {
    expire(m, current_time);
    if (smap_has(&m->expiry, token_id)) authentication_manager_generate(m, token_id, current_time);
}

int authentication_manager_count(AuthenticationManager *m, int current_time) {
    expire(m, current_time);
    return m->expiry.map.size;
}

void authentication_manager_free(AuthenticationManager *m) {
    while (m->first) drop_first(m);
    smap_free(&m->expiry);
    free(m);
}
