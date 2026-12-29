#include "broken_calculator.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, broken_calc(2, 3));
    CHECK_INT(2, broken_calc(5, 8));
    CHECK_INT(3, broken_calc(3, 10));
    CHECK_INT(7, broken_calc(10, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
