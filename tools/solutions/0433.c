//// h
/* Returns the fewest one-letter changes from start_gene to end_gene through genes of the bank, or -1. */
int min_mutation(const char *start_gene, const char *end_gene, char *const *bank, int n);
//// v1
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
//// v2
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
//// test
TEST(one) {
    CHECK_INT(1, min_mutation("AACCGGTT", "AACCGGTA", STRS("AACCGGTA")));
}

TEST(two) {
    CHECK_INT(2, min_mutation("AACCGGTT", "AAACGGTA", STRS("AACCGGTA", "AACCGCTA", "AAACGGTA")));
}

TEST(impossible) {
    CHECK_INT(-1, min_mutation("AAAAAAAA", "CCCCCCCC", STRS("AAAAAAAC", "CCCCCCCC")));
    CHECK_INT(-1, min_mutation("AACCGGTT", "AACCGGTA", NULL, 0));
}
