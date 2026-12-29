#include "consecutive_numbers_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, consecutive_numbers_sum(5));
    CHECK_INT(3, consecutive_numbers_sum(9));
    CHECK_INT(4, consecutive_numbers_sum(15));
    CHECK_INT(1, consecutive_numbers_sum(16));
    CHECK_INT(6, consecutive_numbers_sum(90));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
