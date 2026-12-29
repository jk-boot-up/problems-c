#include "deci_binary_partition.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_partitions("32"));
    CHECK_INT(8, min_partitions("82734"));
    CHECK_INT(9, min_partitions("27346209830709182346"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
