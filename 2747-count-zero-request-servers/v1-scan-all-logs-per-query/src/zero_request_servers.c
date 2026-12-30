#include "zero_request_servers.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out) {
    bool *active = xmalloc(((size_t)n + 1) * sizeof *active);
    for (int i = 0; i < count; i++) {
        memset(active, 0, ((size_t)n + 1) * sizeof *active);
        out[i] = n;
        for (int j = 0; j < m; j++) {
            int server = logs[j][0], time = logs[j][1];
            if (time < queries[i] - x || time > queries[i] || active[server]) continue;
            active[server] = true;
            out[i]--;
        }
    }
    free(active);
}
