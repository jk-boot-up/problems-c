#include "num_array.h"
#include "test.h"

TEST(example) {
    NumArray *a = num_array_create(INTS(1, 3, 5));
    CHECK_INT(9, num_array_sum_range(a, 0, 2));
    num_array_update(a, 1, 2);
    CHECK_INT(8, num_array_sum_range(a, 0, 2));
    CHECK_INT(2, num_array_sum_range(a, 1, 1));
    num_array_free(a);
}

/* Returns a number from 0 to limit - 1; the same sequence in every run. */
static int random_below(int limit) {
    static unsigned seed = 7;
    seed = seed * 1103515245u + 12345u;
    return (int)(seed / 65536 % (unsigned)limit);
}

TEST(matches_brute_force) {
    int ref[50];
    for (int i = 0; i < 50; i++) ref[i] = random_below(201) - 100;
    NumArray *a = num_array_create(ref, 50);
    for (int step = 0; step < 2000; step++) {
        if (random_below(2) == 0) {
            int i = random_below(50);
            ref[i] = random_below(201) - 100;
            num_array_update(a, i, ref[i]);
        } else {
            int l = random_below(50), r = l + random_below(50 - l), sum = 0;
            for (int i = l; i <= r; i++) sum += ref[i];
            CHECK_INT(sum, num_array_sum_range(a, l, r));
        }
    }
    num_array_free(a);
}

int main(void) {
    RUN(example);
    RUN(matches_brute_force);
    return test_failures != 0;
}
