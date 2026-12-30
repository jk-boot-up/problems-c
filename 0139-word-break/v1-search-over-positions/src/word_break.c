#include "word_break.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool word_break(const char *s, char *const *word_dict, int n) {
    int length = (int)strlen(s), head = 0, tail = 0;
    bool *seen = xcalloc((size_t)length + 1, sizeof *seen);
    int *queue = xmalloc((size_t)(length + 1) * sizeof *queue); /* positions where a word may start */
    queue[tail++] = 0;
    while (head < tail && !seen[length]) {
        int from = queue[head++];
        for (int i = 0; i < n; i++) {
            size_t len = strlen(word_dict[i]);
            if (strncmp(s + from, word_dict[i], len) != 0) continue;
            int to = from + (int)len;
            if (seen[to]) continue;
            seen[to] = true;
            queue[tail++] = to;
        }
    }
    bool reached = seen[length];
    free(seen);
    free(queue);
    return reached;
}
