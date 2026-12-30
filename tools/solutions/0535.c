//// h
/* Turns long addresses into short ones and back. Release it with tiny_url_free. */
typedef struct TinyUrl TinyUrl;

TinyUrl *tiny_url_create(void);
/* Returns a short address for long_url; the caller frees it. */
char *tiny_url_encode(TinyUrl *t, const char *long_url);
/* Returns the long address for one that tiny_url_encode returned; it belongs to t. */
const char *tiny_url_decode(const TinyUrl *t, const char *short_url);
void tiny_url_free(TinyUrl *t);
//// v1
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
//// v2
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
//// test
TEST(decodes_what_it_encoded) {
    TinyUrl *t = tiny_url_create();
    char *codes[200], url[80];
    for (int i = 0; i < 200; i++) {
        snprintf(url, sizeof url, "https://leetcode.com/problems/design-tinyurl/%d", i);
        codes[i] = tiny_url_encode(t, url);
    }
    for (int i = 0; i < 200; i++) {
        snprintf(url, sizeof url, "https://leetcode.com/problems/design-tinyurl/%d", i);
        CHECK_STR(url, tiny_url_decode(t, codes[i]));
        for (int j = 0; j < i; j++) CHECK(strcmp(codes[i], codes[j]) != 0);
    }
    for (int i = 0; i < 200; i++) free(codes[i]);
    tiny_url_free(t);
}
