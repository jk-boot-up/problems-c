//// h
/* A set of lowercase words that can be searched by prefix. Release it with trie_free. */
typedef struct Trie Trie;

Trie *trie_create(void);
void trie_insert(Trie *t, const char *word);
bool trie_search(const Trie *t, const char *word);
bool trie_starts_with(const Trie *t, const char *prefix);
void trie_free(Trie *t);
//// v1
struct Trie {
    StrVec words; /* always sorted */
};

Trie *trie_create(void) { return xcalloc(1, sizeof(Trie)); }

/* Index of the first word that is not smaller than s. */
static int ceiling(const Trie *t, const char *s) {
    int lo = 0, hi = t->words.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (strcmp(t->words.data[mid], s) < 0) lo = mid + 1; else hi = mid;
    }
    return lo;
}

bool trie_search(const Trie *t, const char *word) {
    int i = ceiling(t, word);
    return i < t->words.len && strcmp(t->words.data[i], word) == 0;
}

void trie_insert(Trie *t, const char *word) {
    if (trie_search(t, word)) return;
    int at = ceiling(t, word);
    strvec_push(&t->words, copy_str(word));
    char **data = t->words.data, *added = data[t->words.len - 1];
    memmove(data + at + 1, data + at, (size_t)(t->words.len - 1 - at) * sizeof *data);
    data[at] = added;
}

bool trie_starts_with(const Trie *t, const char *prefix) {
    int i = ceiling(t, prefix);
    return i < t->words.len && strncmp(t->words.data[i], prefix, strlen(prefix)) == 0;
}

void trie_free(Trie *t) {
    strvec_free(&t->words);
    free(t);
}
//// v2
struct Trie { /* a node; the root is the trie itself */
    Trie *children[26];
    bool end;
};

Trie *trie_create(void) { return xcalloc(1, sizeof(Trie)); }

void trie_insert(Trie *t, const char *word) {
    for (; *word; word++) {
        Trie **child = &t->children[*word - 'a'];
        if (!*child) *child = trie_create();
        t = *child;
    }
    t->end = true;
}

static const Trie *walk(const Trie *t, const char *s) {
    for (; *s && t; s++) t = t->children[*s - 'a'];
    return t;
}

bool trie_search(const Trie *t, const char *word) {
    const Trie *n = walk(t, word);
    return n && n->end;
}

bool trie_starts_with(const Trie *t, const char *prefix) { return walk(t, prefix) != NULL; }

void trie_free(Trie *t) {
    if (!t) return;
    for (int i = 0; i < 26; i++) trie_free(t->children[i]);
    free(t);
}
//// sub
A `TreeSet` keeps the words sorted. => A sorted array keeps the words in order.
is found with `ceiling`; => is found with a binary search;
//// test
TEST(example) {
    Trie *t = trie_create();
    trie_insert(t, "apple");
    CHECK(trie_search(t, "apple"));
    CHECK(!trie_search(t, "app"));
    CHECK(trie_starts_with(t, "app"));
    trie_insert(t, "app");
    CHECK(trie_search(t, "app"));
    CHECK(!trie_starts_with(t, "b"));
    trie_free(t);
}
