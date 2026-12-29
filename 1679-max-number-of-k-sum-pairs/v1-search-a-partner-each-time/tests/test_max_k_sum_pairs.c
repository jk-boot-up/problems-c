#include "max_k_sum_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_operations(INTS(1, 2, 3, 4), 5));
    CHECK_INT(1, max_operations(INTS(3, 1, 3, 4, 3), 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
