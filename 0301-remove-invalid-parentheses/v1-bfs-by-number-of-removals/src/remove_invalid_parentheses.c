#include "remove_invalid_parentheses.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

static bool valid(const char *s) {
    int depth = 0;
    for (; *s; s++) {
        if (*s == '(') depth++;
        else if (*s == ')' && --depth < 0) return false;
    }
    return depth == 0;
}

/* Returns a copy of s without the character at i. */
static char *without(const char *s, int i) {
    char *copy = copy_str(s);
    memmove(copy + i, copy + i + 1, strlen(s) - (size_t)i);
    return copy;
}

StrVec remove_invalid_parentheses(const char *s) {
    StrMap seen = {0};
    StrVec level = {0}, out = {0};
    smap_add(&seen, s);
    strvec_push(&level, copy_str(s));
    while (true) {
        for (int k = 0; k < level.len; k++) {
            if (valid(level.data[k])) strvec_push(&out, copy_str(level.data[k]));
        }
        if (out.len > 0) break;
        StrVec next = {0};
        for (int k = 0; k < level.len; k++) {
            const char *t = level.data[k];
            for (int i = 0; t[i]; i++) {
                if (t[i] != '(' && t[i] != ')') continue;
                char *shorter = without(t, i);
                if (smap_add(&seen, shorter)) strvec_push(&next, shorter);
                else free(shorter);
            }
        }
        strvec_free(&level);
        level = next;
    }
    strvec_free(&level);
    smap_free(&seen);
    return out;
}
