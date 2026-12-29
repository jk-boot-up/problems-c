#include "even_partitions.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_partitions(INTS(10, 10, 3, 7, 6)));
    CHECK_INT(0, count_partitions(INTS(1, 2, 2)));
    CHECK_INT(3, count_partitions(INTS(2, 4, 6, 8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
