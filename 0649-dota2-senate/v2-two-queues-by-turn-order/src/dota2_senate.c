#include "dota2_senate.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

const char *predict_party_victory(const char *senate) {
    int n = (int)strlen(senate), r_head = 0, r_tail = 0, d_head = 0, d_tail = 0;
    int *r = xmalloc(2 * (size_t)n * sizeof *r), *d = xmalloc(2 * (size_t)n * sizeof *d); /* queues of turns */
    for (int i = 0; i < n; i++) {
        if (senate[i] == 'R') r[r_tail++] = i; else d[d_tail++] = i;
    }
    while (r_head < r_tail && d_head < d_tail) {
        int a = r[r_head++], b = d[d_head++];
        if (a < b) r[r_tail++] = a + n; else d[d_tail++] = b + n;
    }
    bool dire = r_head == r_tail;
    free(r);
    free(d);
    return dire ? "Dire" : "Radiant";
}
