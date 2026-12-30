#include "word_ladder_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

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
