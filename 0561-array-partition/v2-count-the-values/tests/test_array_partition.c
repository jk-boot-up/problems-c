#include "array_partition.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, array_pair_sum(INTS(1, 4, 3, 2)));
    CHECK_INT(9, array_pair_sum(INTS(6, 2, 6, 5, 1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
