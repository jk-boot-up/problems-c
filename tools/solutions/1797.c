//// h
/*
 * Tokens that expire a fixed time after they were created or renewed last. The times of all calls rise strictly. Release it
 * with authentication_manager_free.
 */
typedef struct AuthenticationManager AuthenticationManager;

AuthenticationManager *authentication_manager_create(int time_to_live);
/* Creates a token; the id is copied. */
void authentication_manager_generate(AuthenticationManager *m, const char *token_id, int current_time);
/* Renews the token if it exists and has not expired. */
void authentication_manager_renew(AuthenticationManager *m, const char *token_id, int current_time);
/* Returns the number of tokens that have not expired. */
int authentication_manager_count(AuthenticationManager *m, int current_time);
void authentication_manager_free(AuthenticationManager *m);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    AuthenticationManager *m = authentication_manager_create(5);
    authentication_manager_renew(m, "aaa", 1);
    authentication_manager_generate(m, "aaa", 2);
    CHECK_INT(1, authentication_manager_count(m, 6));
    authentication_manager_generate(m, "bbb", 7);
    authentication_manager_renew(m, "aaa", 8);
    authentication_manager_renew(m, "bbb", 10);
    CHECK_INT(0, authentication_manager_count(m, 15));
    authentication_manager_generate(m, "c", 16);
    authentication_manager_renew(m, "c", 18);
    CHECK_INT(1, authentication_manager_count(m, 21));
    CHECK_INT(0, authentication_manager_count(m, 23));
    authentication_manager_generate(m, "left", 30);
    authentication_manager_free(m);
}
