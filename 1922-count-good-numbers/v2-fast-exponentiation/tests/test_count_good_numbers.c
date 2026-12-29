#include "count_good_numbers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, count_good_numbers(1));
    CHECK_INT(400, count_good_numbers(4));
    CHECK_INT(564908303, count_good_numbers(50));
    CHECK_INT(2000, count_good_numbers(5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
