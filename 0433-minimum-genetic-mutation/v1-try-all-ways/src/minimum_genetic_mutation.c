#include "minimum_genetic_mutation.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static bool one_apart(const char *a, const char *b) {
    int different = 0;
    for (int i = 0; a[i]; i++) different += a[i] != b[i];
    return different == 1;
}

/* Fewest steps from gene to goal over unused genes, or more than n if there is no way. */
static int search(const char *gene, const char *goal, char *const *bank, int n, bool *used) {
    if (strcmp(gene, goal) == 0) return 0;
    int best = n + 1;
    for (int i = 0; i < n; i++) {
        if (used[i] || !one_apart(gene, bank[i])) continue;
        used[i] = true;
        best = imin(best, 1 + search(bank[i], goal, bank, n, used));
        used[i] = false;
    }
    return best;
}

int min_mutation(const char *start_gene, const char *end_gene, char *const *bank, int n) {
    bool *used = xcalloc((size_t)n + 1, sizeof *used);
    int steps = search(start_gene, end_gene, bank, n, used);
    free(used);
    return steps > n ? -1 : steps;
}
