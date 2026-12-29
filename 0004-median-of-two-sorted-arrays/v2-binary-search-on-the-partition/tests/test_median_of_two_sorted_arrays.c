#include "median_of_two_sorted_arrays.h"
#include "test.h"

TEST(odd) {
    CHECK_NEAR(2.0, find_median_sorted_arrays(INTS(1, 3), INTS(2)));
}

TEST(even) {
    CHECK_NEAR(2.5, find_median_sorted_arrays(INTS(1, 2), INTS(3, 4)));
}

TEST(one_empty) {
    CHECK_NEAR(3.0, find_median_sorted_arrays(NULL, 0, INTS(1, 3, 5)));
}

TEST(interleaved) {
    CHECK_NEAR(4.5, find_median_sorted_arrays(INTS(1, 3, 5, 7), INTS(2, 4, 6, 8)));
}

int main(void) {
    RUN(odd);
    RUN(even);
    RUN(one_empty);
    RUN(interleaved);
    return test_failures != 0;
}
