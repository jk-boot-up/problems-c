#include "special_binary_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

static bool special(const char *begin, const char *end) {
    int open = 0;
    for (; begin < end && open >= 0; begin++) open += *begin == '1' ? 1 : -1;
    return open == 0;
}

char *make_largest_special(const char *s) {
    int n = (int)strlen(s), best = 0;
    StrMap seen = {0};
    StrVec todo = {0}; /* all strings found so far, also the queue */
    smap_add(&seen, s);
    strvec_push(&todo, copy_str(s));
    for (int head = 0; head < todo.len; head++) {
        const char *t = todo.data[head];
        if (strcmp(t, todo.data[best]) > 0) best = head;
        for (int i = 0; i < n; i++) {
            for (int j = i + 2; j < n; j += 2) {
                if (!special(t + i, t + j)) continue;
                for (int k = j + 2; k <= n; k += 2) {
                    if (!special(t + j, t + k)) continue;
                    StrBuf next = {0};
                    sb_mem(&next, t, i);
                    sb_mem(&next, t + j, k - j);
                    sb_mem(&next, t + i, j - i);
                    sb_str(&next, t + k);
                    char *text = sb_take(&next);
                    if (smap_add(&seen, text)) strvec_push(&todo, text); else free(text);
                }
            }
        }
    }
    char *result = copy_str(todo.data[best]);
    smap_free(&seen);
    strvec_free(&todo);
    return result;
}
