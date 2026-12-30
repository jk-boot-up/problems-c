//// h
/* Writes to out[i] the number of days from day i until a warmer one, or 0 if there is none. */
void daily_temperatures(const int *temperatures, int n, int *out);
//// v1
void daily_temperatures(const int *temperatures, int n, int *out) {
    for (int day = 0; day < n; day++) {
        int next = day + 1;
        while (next < n && temperatures[next] <= temperatures[day]) next++;
        out[day] = next < n ? next - day : 0;
    }
}
//// v2
void daily_temperatures(const int *temperatures, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* days that still wait for a warmer one */
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        while (size > 0 && temperatures[stack[size - 1]] < temperatures[i]) {
            int j = stack[--size];
            out[j] = i - j;
        }
        stack[size++] = i;
    }
    free(stack);
}
//// test
TEST(examples) {
    int out[8];
    daily_temperatures(INTS(73, 74, 75, 71, 69, 72, 76, 73), out);
    CHECK_ARR(out, 8, 1, 1, 4, 2, 1, 1, 0, 0);
    daily_temperatures(INTS(30, 40, 50, 60), out);
    CHECK_ARR(out, 4, 1, 1, 1, 0);
}
