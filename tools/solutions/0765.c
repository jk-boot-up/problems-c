//// h
/*
 * n people sit in a row of n / 2 sofas with two seats. The persons 2 * i and 2 * i + 1 are a couple. Returns the fewest swaps
 * of two people until all couples share a sofa.
 */
int min_swaps_couples(const int *row, int n);
//// v1
static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int min_swaps_couples(const int *row, int n) {
    int *parent = xmalloc((size_t)n * sizeof *parent), swaps = 0;
    for (int i = 0; i < n / 2; i++) parent[i] = i;
    for (int i = 0; i < n; i += 2) {
        int a = find(parent, row[i] / 2), b = find(parent, row[i + 1] / 2);
        if (a == b) continue;
        parent[a] = b;
        swaps++;
    }
    free(parent);
    return swaps;
}
//// v2
int min_swaps_couples(const int *row, int n) {
    int *people = copy_ints(row, n), *seat = xmalloc((size_t)n * sizeof *seat), swaps = 0;
    for (int i = 0; i < n; i++) seat[people[i]] = i;
    for (int i = 0; i < n; i += 2) {
        int partner = people[i] ^ 1, other = people[i + 1], from = seat[partner];
        if (other == partner) continue;
        people[from] = other;
        seat[other] = from;
        people[i + 1] = partner;
        seat[partner] = i + 1;
        swaps++;
    }
    free(people);
    free(seat);
    return swaps;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_swaps_couples(INTS(0, 2, 1, 3)));
    CHECK_INT(0, min_swaps_couples(INTS(3, 2, 0, 1)));
    CHECK_INT(2, min_swaps_couples(INTS(0, 2, 4, 1, 3, 5)));
}
