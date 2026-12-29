#include "uncommon_substring.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

static bool is_uncommon(char *const *words, int n, int own, const char *part) {
    for (int i = 0; i < n; i++) {
        if (i != own && strstr(words[i], part)) return false;
    }
    return true;
}

StrVec shortest_substrings(char *const *words, int n) {
    StrVec out = {0};
    for (int w = 0; w < n; w++) {
        int size = (int)strlen(words[w]);
        char *best = copy_str("");
        for (int length = 1; length <= size && !*best; length++) {
            for (int i = 0; i + length <= size; i++) {
                char *part = copy_mem(words[w] + i, length);
                if ((!*best || strcmp(part, best) < 0) && is_uncommon(words, n, w, part)) {
                    char *old = best;
                    best = part;
                    part = old;
                }
                free(part);
            }
        }
        strvec_push(&out, best);
    }
    return out;
}
