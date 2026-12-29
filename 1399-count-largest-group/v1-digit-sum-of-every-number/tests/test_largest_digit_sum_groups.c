#include "largest_digit_sum_groups.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_largest_group(13));
    CHECK_INT(2, count_largest_group(2));
    CHECK_INT(6, count_largest_group(15));
    CHECK_INT(5, count_largest_group(24));
    CHECK_INT(1, count_largest_group(10000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
