#include "possible_bipartition.h"
#include "test.h"

TEST(examples) {
    CHECK(possible_bipartition(4, ROWS(2, {1, 2}, {1, 3}, {2, 4})));
    CHECK(!possible_bipartition(3, ROWS(2, {1, 2}, {1, 3}, {2, 3})));
    CHECK(!possible_bipartition(5, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {1, 5})));
    CHECK(possible_bipartition(1, NULL, 0));
    CHECK(possible_bipartition(6, ROWS(2, {1, 2}, {3, 4}, {5, 6}, {1, 4}, {3, 6})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
