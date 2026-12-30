//// h
/* Writes the first two neighbouring primes from left to right with the smallest distance to out, or -1 and -1. */
void closest_primes(int left, int right, int out[2]);
//// v1
static bool is_prime(int x) {
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}

void closest_primes(int left, int right, int out[2]) {
    int last = -1;
    out[0] = out[1] = -1;
    for (int x = imax(2, left); x <= right; x++) {
        if (!is_prime(x)) continue;
        if (last > 0 && (out[0] < 0 || x - last < out[1] - out[0])) {
            out[0] = last;
            out[1] = x;
        }
        if (out[0] > 0 && out[1] - out[0] <= 2) return; /* no later pair is closer */
        last = x;
    }
}
//// v2
void closest_primes(int left, int right, int out[2]) {
    bool *composite = xcalloc((size_t)right + 1, sizeof *composite);
    for (int p = 2; p * p <= right; p++) {
        if (composite[p]) continue;
        for (int m = p * p; m <= right; m += p) composite[m] = true;
    }
    int last = -1;
    out[0] = out[1] = -1;
    for (int x = imax(2, left); x <= right; x++) {
        if (composite[x]) continue;
        if (last > 0 && (out[0] < 0 || x - last < out[1] - out[0])) {
            out[0] = last;
            out[1] = x;
        }
        last = x;
    }
    free(composite);
}
//// test
TEST(examples) {
    int out[2];
    closest_primes(10, 19, out);
    CHECK_ARR(out, 2, 11, 13);
    closest_primes(4, 6, out);
    CHECK_ARR(out, 2, -1, -1);
    closest_primes(1, 1000000, out);
    CHECK_ARR(out, 2, 2, 3);
    closest_primes(19, 31, out);
    CHECK_ARR(out, 2, 29, 31);
    closest_primes(1, 1, out);
    CHECK_ARR(out, 2, -1, -1);
}
