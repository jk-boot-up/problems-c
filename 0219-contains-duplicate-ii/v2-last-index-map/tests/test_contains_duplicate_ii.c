#include "contains_duplicate_ii.h"
#include "test.h"

TEST(far_apart_but_within_k) {
    CHECK(contains_nearby_duplicate(INTS(1, 2, 3, 1), 3));
}

TEST(adjacent) {
    CHECK(contains_nearby_duplicate(INTS(1, 0, 1, 1), 1));
}

TEST(too_far) {
    CHECK(!contains_nearby_duplicate(INTS(1, 2, 3, 1, 2, 3), 2));
}

int main(void) {
    RUN(far_apart_but_within_k);
    RUN(adjacent);
    RUN(too_far);
    return test_failures != 0;
}
