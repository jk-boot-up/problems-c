#include "contains_duplicate_iii.h"
#include "test.h"

TEST(examples) {
    CHECK(contains_nearby_almost_duplicate(INTS(1, 2, 3, 1), 3, 0));
    CHECK(!contains_nearby_almost_duplicate(INTS(1, 5, 9, 1, 5, 9), 2, 3));
    CHECK(contains_nearby_almost_duplicate(INTS(1, 0, 1, 1), 1, 2));
}

TEST(negatives_and_extremes) {
    CHECK(!contains_nearby_almost_duplicate(INTS(-3, 3), 2, 4));
    CHECK(contains_nearby_almost_duplicate(INTS(-3, 3), 2, 6));
    CHECK(!contains_nearby_almost_duplicate(INTS(INT_MIN, INT_MAX), 1, INT_MAX));
    CHECK(contains_nearby_almost_duplicate(INTS(-1, -1), 1, 0));
}

TEST(window_limit) {
    CHECK(!contains_nearby_almost_duplicate(INTS(1, 2, 3, 1), 2, 0));
    CHECK(contains_nearby_almost_duplicate(INTS(8, 7, 15, 1, 6, 1, 9, 15), 1, 3));
}

int main(void) {
    RUN(examples);
    RUN(negatives_and_extremes);
    RUN(window_limit);
    return test_failures != 0;
}
