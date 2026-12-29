#include "word_ladder.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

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
