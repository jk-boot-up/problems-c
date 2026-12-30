#include "tiny_url_codec.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static const char SYMBOLS[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char BASE[] = "http://tinyurl.com/";

struct TinyUrl {
    StrVec urls;
};

TinyUrl *tiny_url_create(void) { return xcalloc(1, sizeof(TinyUrl)); }

char *tiny_url_encode(TinyUrl *t, const char *long_url) {
    char code[8];
    int id = t->urls.len, at = 7;
    strvec_push(&t->urls, copy_str(long_url));
    code[at] = '\0';
    do { /* from the last digit to the first */
        code[--at] = SYMBOLS[id % 62];
        id /= 62;
    } while (id > 0);
    StrBuf url = {0};
    sb_str(&url, BASE);
    sb_str(&url, code + at);
    return sb_take(&url);
}

const char *tiny_url_decode(const TinyUrl *t, const char *short_url) {
    int id = 0;
    for (const char *c = short_url + strlen(BASE); *c; c++) id = id * 62 + (int)(strchr(SYMBOLS, *c) - SYMBOLS);
    return t->urls.data[id];
}

void tiny_url_free(TinyUrl *t) {
    strvec_free(&t->urls);
    free(t);
}
