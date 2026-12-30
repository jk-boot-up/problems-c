#include "tiny_url_codec.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

static const char SYMBOLS[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char BASE[] = "http://tinyurl.com/";

struct TinyUrl {
    StrMap by_code; /* code -> pointer to the long address */
};

TinyUrl *tiny_url_create(void) { return xcalloc(1, sizeof(TinyUrl)); }

char *tiny_url_encode(TinyUrl *t, const char *long_url) {
    char code[7] = "";
    do {
        for (int i = 0; i < 6; i++) code[i] = SYMBOLS[rand() % 62];
    } while (smap_has(&t->by_code, code));
    smap_put(&t->by_code, code, (intptr_t)copy_str(long_url));
    StrBuf url = {0};
    sb_str(&url, BASE);
    sb_str(&url, code);
    return sb_take(&url);
}

const char *tiny_url_decode(const TinyUrl *t, const char *short_url) {
    return (const char *)(intptr_t)smap_get(&t->by_code, short_url + strlen(BASE), 0);
}

void tiny_url_free(TinyUrl *t) {
    for (MapEntry *e = NULL; (e = smap_next(&t->by_code, e));) free((char *)(intptr_t)e->value);
    smap_free(&t->by_code);
    free(t);
}
