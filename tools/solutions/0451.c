//// h
/* Returns the characters of s sorted by frequency, the most frequent first; the caller frees the text. */
char *frequency_sort(const char *s);
//// v1
typedef struct {
    int count;
    char letter;
} Item;

static int by_count(const void *a, const void *b) {
    const Item *p = a, *q = b;
    return p->count != q->count ? cmp_int(&q->count, &p->count) : p->letter - q->letter;
}

char *frequency_sort(const char *s) {
    int count[128] = {0};
    size_t n = strlen(s);
    Item *items = xmalloc((n + 1) * sizeof *items);
    char *out = copy_str(s);
    for (size_t i = 0; i < n; i++) count[(int)s[i]]++;
    for (size_t i = 0; i < n; i++) items[i] = (Item){count[(int)s[i]], s[i]};
    qsort(items, n, sizeof *items, by_count);
    for (size_t i = 0; i < n; i++) out[i] = items[i].letter;
    free(items);
    return out;
}
//// v2
char *frequency_sort(const char *s) {
    int count[128] = {0}, n = (int)strlen(s);
    for (int i = 0; i < n; i++) count[(int)s[i]]++;
    Vec *buckets = xcalloc((size_t)n + 1, sizeof *buckets); /* buckets[f] = letters that occur f times */
    for (int c = 0; c < 128; c++) {
        if (count[c] > 0) vec_push(&buckets[count[c]], c);
    }
    StrBuf out = {0};
    for (int f = n; f > 0; f--) {
        for (int i = 0; i < buckets[f].len; i++) {
            for (int k = 0; k < f; k++) sb_char(&out, (char)buckets[f].data[i]);
        }
        vec_free(&buckets[f]);
    }
    free(buckets);
    return sb_take(&out);
}
//// test
TEST(sorts) {
    CHECK_STR_FREE("eert", frequency_sort("tree"));
    CHECK_STR_FREE("aaaccc", frequency_sort("cccaaa"));
    CHECK_STR_FREE("bbAa", frequency_sort("Aabb"));
    CHECK_STR_FREE("a", frequency_sort("a"));
    CHECK_STR_FREE("4442255a", frequency_sort("2a554442"));
}
