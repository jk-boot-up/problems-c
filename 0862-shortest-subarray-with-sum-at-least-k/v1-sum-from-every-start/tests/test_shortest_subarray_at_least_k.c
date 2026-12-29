#include "shortest_subarray_at_least_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, shortest_subarray(INTS(1), 1));
    CHECK_INT(-1, shortest_subarray(INTS(1, 2), 4));
    CHECK_INT(3, shortest_subarray(INTS(2, -1, 2), 3));
    CHECK_INT(2, shortest_subarray(INTS(84, -37, 32, 40, 95), 135));
    CHECK_INT(3, shortest_subarray(INTS(84, -37, 32, 40, 95), 167));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
