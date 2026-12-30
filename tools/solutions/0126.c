//// h
/*
 * All words have the same length; a step changes one letter, and every word after the first one must be in the list of n
 * different words. Returns all shortest ways from begin_word to end_word (two different words), each as one string with
 * spaces between the words, in any order. The caller frees them.
 */
StrVec find_ladders(const char *begin_word, const char *end_word, char *const *words, int n);
//// v1
static bool one_apart(const char *a, const char *b) {
    int different = 0;
    for (; *a; a++, b++) different += *a != *b;
    return different == 1;
}

StrVec find_ladders(const char *begin_word, const char *end_word, char *const *words, int n) {
    size_t length = strlen(begin_word);
    StrVec level = {0}, ladders = {0};
    int *used = xcalloc((size_t)n, sizeof *used); /* the level in which each word was used, or 0 */
    for (int i = 0; i < n; i++) used[i] = strcmp(words[i], begin_word) == 0 ? -1 : 0;
    strvec_push(&level, copy_str(begin_word));
    for (int depth = 1; level.len > 0 && ladders.len == 0; depth++) {
        StrVec next = {0};
        for (int p = 0; p < level.len; p++) {
            const char *path = level.data[p], *last = path + strlen(path) - length;
            for (int i = 0; i < n; i++) {
                if ((used[i] != 0 && used[i] != depth) || !one_apart(last, words[i])) continue;
                used[i] = depth;
                StrBuf longer = {0};
                sb_str(&longer, path);
                sb_char(&longer, ' ');
                sb_str(&longer, words[i]);
                strvec_push(strcmp(words[i], end_word) == 0 ? &ladders : &next, sb_take(&longer));
            }
        }
        strvec_free(&level);
        level = next;
    }
    strvec_free(&level);
    free(used);
    return ladders;
}
//// v2
typedef struct {
    const char **words; /* the start word is the last one */
    StrMap index;       /* word -> index */
    int *distance;      /* from the start word, or -1 */
    int length;         /* of each word */
} Graph;

/* Returns the indices of all words with one different letter. The caller frees them. */
static Vec neighbours(const Graph *g, int word) {
    Vec out = {0};
    char *text = copy_str(g->words[word]);
    for (char *c = text; *c; c++) {
        char old = *c;
        for (char x = 'a'; x <= 'z'; x++) {
            *c = x;
            const long long *found = x == old ? NULL : smap_find(&g->index, text);
            if (found) vec_push(&out, (int)*found);
        }
        *c = old;
    }
    free(text);
    return out;
}

static void walk_back(const Graph *g, Vec *path, StrVec *ladders) {
    int word = vec_top(path), d = g->distance[word];
    if (d == 0) {
        StrBuf ladder = {0};
        for (int i = path->len - 1; i >= 0; i--) {
            sb_str(&ladder, g->words[path->data[i]]);
            if (i > 0) sb_char(&ladder, ' ');
        }
        strvec_push(ladders, sb_take(&ladder));
        return;
    }
    Vec near = neighbours(g, word);
    for (int i = 0; i < near.len; i++) {
        if (g->distance[near.data[i]] != d - 1) continue;
        vec_push(path, near.data[i]);
        walk_back(g, path, ladders);
        vec_pop(path);
    }
    vec_free(&near);
}

StrVec find_ladders(const char *begin_word, const char *end_word, char *const *words, int n) {
    StrVec ladders = {0};
    Graph g = {.words = xmalloc(((size_t)n + 1) * sizeof *g.words), .distance = xmalloc(((size_t)n + 1) * sizeof *g.distance)};
    for (int i = 0; i <= n; i++) {
        g.words[i] = i < n ? words[i] : begin_word;
        g.distance[i] = i < n ? -1 : 0;
        smap_put(&g.index, g.words[i], i);
    }
    int end = (int)smap_get(&g.index, end_word, -1), tail = 0, *queue = xmalloc(((size_t)n + 1) * sizeof *queue);
    queue[tail++] = n;
    for (int head = 0; end >= 0 && head < tail && g.distance[end] < 0; head++) {
        Vec near = neighbours(&g, queue[head]);
        for (int i = 0; i < near.len; i++) {
            if (g.distance[near.data[i]] >= 0) continue;
            g.distance[near.data[i]] = g.distance[queue[head]] + 1;
            queue[tail++] = near.data[i];
        }
        vec_free(&near);
    }
    if (end >= 0 && g.distance[end] >= 0) {
        Vec path = {0};
        vec_push(&path, end);
        walk_back(&g, &path, &ladders);
        vec_free(&path);
    }
    free(g.words);
    free(g.distance);
    free(queue);
    smap_free(&g.index);
    return ladders;
}
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[hit hot dot dog cog,hit hot lot log cog]",
                     find_ladders("hit", "cog", STRS("hot", "dot", "dog", "lot", "log", "cog")));
    CHECK_STRVEC_ANY("[]", find_ladders("hit", "cog", STRS("hot", "dot", "dog", "lot", "log")));
    CHECK_STRVEC_ANY("[a c]", find_ladders("a", "c", STRS("a", "b", "c")));
}
