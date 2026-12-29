#include "number_of_digit_one.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_digit_one(13));
    CHECK_INT(0, count_digit_one(0));
    CHECK_INT(1, count_digit_one(1));
    CHECK_INT(301, count_digit_one(1000));
    CHECK_INT(600001, count_digit_one(1000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
