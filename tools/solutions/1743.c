//// h
/*
 * The pairs, in any order, are all neighbours in an array of count + 1 different numbers. Writes this array, in one of its
 * two directions, to out.
 */
void restore_array(int (*pairs)[2], int count, int *out);
//// v1
void restore_array(int (*pairs)[2], int count, int *out) {
    int *chain = xmalloc((size_t)(2 * count + 2) * sizeof *chain), first = count, last = count + 1; /* grows from the middle */
    bool *used = xcalloc((size_t)count, sizeof *used);
    chain[first] = pairs[0][0];
    chain[last] = pairs[0][1];
    used[0] = true;
    while (last - first < count) {
        for (int i = 1; i < count; i++) {
            if (used[i]) continue;
            int a = pairs[i][0], b = pairs[i][1];
            used[i] = true;
            if (chain[first] == a) chain[--first] = b;
            else if (chain[first] == b) chain[--first] = a;
            else if (chain[last] == a) chain[++last] = b;
            else if (chain[last] == b) chain[++last] = a;
            else used[i] = false;
        }
    }
    memcpy(out, chain + first, (size_t)(count + 1) * sizeof *out);
    free(chain);
    free(used);
}
//// v2
typedef struct {
    int near[2], size; /* the neighbours of a number */
} Neighbours;

static Neighbours *neighbours_of(int number, HashMap *index_of, Neighbours *all) {
    if (!map_has(index_of, number)) map_put(index_of, number, index_of->size);
    return &all[map_get(index_of, number, 0)];
}

void restore_array(int (*pairs)[2], int count, int *out) {
    HashMap index_of = {0}; /* number -> index in all */
    Neighbours *all = xcalloc((size_t)count + 1, sizeof *all);
    for (int i = 0; i < count; i++) {
        for (int side = 0; side < 2; side++) {
            Neighbours *n = neighbours_of(pairs[i][side], &index_of, all);
            n->near[n->size++] = pairs[i][1 - side];
        }
    }
    for (int i = 0; i < 2 * count; i++) {
        int number = pairs[i / 2][i % 2];
        if (neighbours_of(number, &index_of, all)->size == 1) out[0] = number; /* an end */
    }
    out[1] = neighbours_of(out[0], &index_of, all)->near[0];
    for (int i = 2; i <= count; i++) {
        const Neighbours *n = neighbours_of(out[i - 1], &index_of, all);
        out[i] = n->near[0] == out[i - 2] ? n->near[1] : n->near[0];
    }
    map_free(&index_of);
    free(all);
}
//// test
static void check(const int *expected, int n) {
    int pairs[8][2], out[8];
    unsigned seed = 7;
    for (int i = 1; i < n; i++) {
        pairs[i - 1][0] = expected[i - i % 2];
        pairs[i - 1][1] = expected[i - 1 + i % 2];
    }
    for (int i = n - 2; i > 0; i--) { /* shuffle */
        seed = seed * 1103515245u + 12345u;
        int j = (int)(seed / 65536 % (unsigned)(i + 1));
        swap_int(&pairs[i][0], &pairs[j][0]);
        swap_int(&pairs[i][1], &pairs[j][1]);
    }
    restore_array(pairs, n - 1, out);
    bool reversed = out[0] != expected[0];
    for (int i = 0; i < n; i++) CHECK_INT(expected[i], out[reversed ? n - 1 - i : i]);
}

TEST(examples) {
    check(INTS(1, 2, 3, 4));
    check(INTS(-2, 4, 1, -3));
    check(INTS(100000, -100000));
    check(INTS(5, 9, -1, 0, 7, 3, 12));
}
