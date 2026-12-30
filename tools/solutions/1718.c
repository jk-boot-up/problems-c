//// h
/*
 * Writes the lexicographically largest sequence of 2n - 1 numbers to out that contains 1 once and each number i from 2 to n
 * twice, with the distance i.
 */
void construct_distanced_sequence(int n, int *out);
//// v1
/* Places the numbers from x down to 1 and keeps the largest complete sequence in best. */
static void place(int *sequence, int *best, int size, int x) {
    if (x == 0) {
        int i = 0;
        while (i < size && sequence[i] == best[i]) i++;
        if (i < size && sequence[i] > best[i]) memcpy(best, sequence, (size_t)size * sizeof *best);
        return;
    }
    int distance = x == 1 ? 0 : x;
    for (int i = 0; i + distance < size; i++) {
        if (sequence[i] != 0 || sequence[i + distance] != 0) continue;
        sequence[i] = sequence[i + distance] = x;
        place(sequence, best, size, x - 1);
        sequence[i] = sequence[i + distance] = 0;
    }
}

void construct_distanced_sequence(int n, int *out) {
    int size = 2 * n - 1, *sequence = xcalloc((size_t)size, sizeof *sequence);
    memset(out, 0, (size_t)size * sizeof *out);
    place(sequence, out, size, n);
    free(sequence);
}
//// v2
static bool fill(int *sequence, bool *used, int n, int place) {
    int size = 2 * n - 1;
    while (place < size && sequence[place] != 0) place++;
    if (place == size) return true;
    for (int x = n; x > 0; x--) {
        int partner = x == 1 ? place : place + x;
        if (used[x] || partner >= size || sequence[partner] != 0) continue;
        used[x] = true;
        sequence[place] = sequence[partner] = x;
        if (fill(sequence, used, n, place + 1)) return true;
        sequence[place] = sequence[partner] = 0;
        used[x] = false;
    }
    return false;
}

void construct_distanced_sequence(int n, int *out) {
    bool *used = xcalloc((size_t)n + 1, sizeof *used);
    memset(out, 0, (size_t)(2 * n - 1) * sizeof *out);
    fill(out, used, n, 0);
    free(used);
}
//// test
TEST(examples) {
    int out[9];
    construct_distanced_sequence(3, out);
    CHECK_ARR(out, 5, 3, 1, 2, 3, 2);
    construct_distanced_sequence(5, out);
    CHECK_ARR(out, 9, 5, 3, 1, 4, 3, 5, 2, 4, 2);
    construct_distanced_sequence(1, out);
    CHECK_ARR(out, 1, 1);
    construct_distanced_sequence(2, out);
    CHECK_ARR(out, 3, 2, 1, 2);
}
