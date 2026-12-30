//// h
/* A trip starts at height 0 and changes by gain[i] in step i. Returns the greatest height reached. */
int largest_altitude(const int *gain, int n);
//// v1
int largest_altitude(const int *gain, int n) {
    int *altitude = xcalloc((size_t)n + 1, sizeof *altitude);
    for (int i = 0; i < n; i++) altitude[i + 1] = altitude[i] + gain[i];
    int best = altitude[0];
    for (int i = 1; i <= n; i++) best = imax(best, altitude[i]);
    free(altitude);
    return best;
}
//// v2
int largest_altitude(const int *gain, int n) {
    int altitude = 0, best = 0;
    for (int i = 0; i < n; i++) {
        altitude += gain[i];
        best = imax(best, altitude);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(1, largest_altitude(INTS(-5, 1, 5, 0, -7)));
    CHECK_INT(0, largest_altitude(INTS(-4, -3, -2, -1, 4, 3, 2)));
}
