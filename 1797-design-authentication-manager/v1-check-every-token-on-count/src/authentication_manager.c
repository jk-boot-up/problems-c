#include "authentication_manager.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

struct AuthenticationManager {
    int time_to_live;
    StrMap expiry; /* id -> time */
};

AuthenticationManager *authentication_manager_create(int time_to_live) {
    AuthenticationManager *m = xcalloc(1, sizeof *m);
    m->time_to_live = time_to_live;
    return m;
}

void authentication_manager_generate(AuthenticationManager *m, const char *token_id, int current_time) {
    smap_put(&m->expiry, token_id, current_time + m->time_to_live);
}

void authentication_manager_renew(AuthenticationManager *m, const char *token_id, int current_time) {
    if (smap_get(&m->expiry, token_id, 0) > current_time) authentication_manager_generate(m, token_id, current_time);
}

int authentication_manager_count(AuthenticationManager *m, int current_time) {
    int alive = 0;
    for (MapEntry *e = NULL; (e = smap_next(&m->expiry, e));) alive += e->value > current_time;
    return alive;
}

void authentication_manager_free(AuthenticationManager *m) {
    smap_free(&m->expiry);
    free(m);
}
