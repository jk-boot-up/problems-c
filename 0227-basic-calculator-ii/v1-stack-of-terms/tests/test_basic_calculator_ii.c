#include "basic_calculator_ii.h"
#include "test.h"

TEST(evaluates) {
    CHECK_INT(7, calculate("3+2*2"));
    CHECK_INT(1, calculate(" 3/2 "));
    CHECK_INT(5, calculate(" 3+5 / 2 "));
    CHECK_INT(13, calculate("14-3/2"));
    CHECK_INT(1, calculate("1-1+1"));
    CHECK_INT(0, calculate("0"));
    CHECK_INT(21, calculate("2*3*4-10/3"));
    CHECK_INT(-1, calculate("1-5/2"));
    CHECK_INT(42, calculate("42"));
}

int main(void) {
    RUN(evaluates);
    return test_failures != 0;
}
