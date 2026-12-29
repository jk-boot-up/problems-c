#include "minimum_genetic_mutation.h"

#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

int min_mutation(const char *start_gene, const char *end_gene, char *const *bank, int n) {
    StrMap steps = {0}; /* gene -> its number of steps, or -1 while it has not been reached */
    for (int i = 0; i < n; i++) smap_put(&steps, bank[i], -1);
    if (!smap_has(&steps, end_gene)) {
        smap_free(&steps);
        return -1;
    }
    smap_put(&steps, start_gene, 0);
    StrVec queue = {0};
    strvec_push(&queue, copy_str(start_gene));
    for (int head = 0; head < queue.len; head++) {
        char *g = queue.data[head];
        long long step = smap_get(&steps, g, -1);
        if (strcmp(g, end_gene) == 0) break;
        for (int i = 0; g[i]; i++) {
            char original = g[i];
            for (const char *c = "ACGT"; *c; c++) {
                g[i] = *c;
                long long *next = smap_find(&steps, g);
                if (next && *next == -1) {
                    *next = step + 1;
                    strvec_push(&queue, copy_str(g));
                }
            }
            g[i] = original;
        }
    }
    int result = (int)smap_get(&steps, end_gene, -1);
    strvec_free(&queue);
    smap_free(&steps);
    return result;
}
