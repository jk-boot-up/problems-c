//// h
/* Returns the number of words on the shortest one-letter-at-a-time ladder from begin_word to end_word, or 0. */
int ladder_length(const char *begin_word, const char *end_word, char *const *word_list, int n);
//// v1
int ladder_length(const char *begin_word, const char *end_word, char *const *word_list, int n) {
    StrMap words = {0}; /* the words we have not reached yet */
    for (int i = 0; i < n; i++) smap_add(&words, word_list[i]);
    StrVec queue = {0};
    int result = 0;
    if (smap_has(&words, end_word)) strvec_push(&queue, copy_str(begin_word));
    for (int head = 0, length = 1; head < queue.len && !result; length++) {
        for (int level_end = queue.len; head < level_end && !result; head++) {
            char *w = queue.data[head];
            if (strcmp(w, end_word) == 0) result = length;
            for (int i = 0; w[i]; i++) {
                char original = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    w[i] = c;
                    if (smap_remove(&words, w)) strvec_push(&queue, copy_str(w));
                }
                w[i] = original;
            }
        }
    }
    strvec_free(&queue);
    smap_free(&words);
    return result;
}
//// v2
/* Moves one step on from every word of front. Returns true if that reaches a word of back. */
static bool advance(StrMap *front, const StrMap *back, StrMap *words) {
    StrMap next = {0};
    bool met = false;
    for (MapEntry *e = smap_next(front, NULL); e && !met; e = smap_next(front, e)) {
        char *w = copy_str(e->str);
        for (int i = 0; w[i] && !met; i++) {
            char original = w[i];
            for (char c = 'a'; c <= 'z' && !met; c++) {
                w[i] = c;
                met = smap_has(back, w);
                if (smap_remove(words, w)) smap_add(&next, w);
            }
            w[i] = original;
        }
        free(w);
    }
    smap_free(front);
    *front = next;
    return met;
}

int ladder_length(const char *begin_word, const char *end_word, char *const *word_list, int n) {
    StrMap words = {0}, front = {0}, back = {0};
    for (int i = 0; i < n; i++) smap_add(&words, word_list[i]);
    int result = 0;
    if (smap_remove(&words, end_word)) {
        smap_remove(&words, begin_word);
        smap_add(&front, begin_word);
        smap_add(&back, end_word);
        for (int length = 2; front.map.size > 0 && back.map.size > 0 && !result; length++) {
            bool smaller = front.map.size <= back.map.size; /* always advance the smaller side */
            if (advance(smaller ? &front : &back, smaller ? &back : &front, &words)) result = length;
        }
    }
    smap_free(&words);
    smap_free(&front);
    smap_free(&back);
    return result;
}
//// test
TEST(reachable) {
    CHECK_INT(5, ladder_length("hit", "cog", STRS("hot", "dot", "dog", "lot", "log", "cog")));
}

TEST(end_missing) {
    CHECK_INT(0, ladder_length("hit", "cog", STRS("hot", "dot", "dog", "lot", "log")));
}

TEST(one_step) {
    CHECK_INT(2, ladder_length("a", "c", STRS("a", "b", "c")));
}
