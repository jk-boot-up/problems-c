#include "basic_calculator.h"
#include "test.h"

TEST(evaluates) {
    CHECK_INT(2, calculate("1 + 1"));
    CHECK_INT(3, calculate(" 2-1 + 2 "));
    CHECK_INT(23, calculate("(1+(4+5+2)-3)+(6+8)"));
    CHECK_INT(-5, calculate("-(2 + 3)"));
    CHECK_INT(3, calculate("1-(  -2)"));
    CHECK_INT(2147483647, calculate("2147483647"));
}

int main(void) {
    RUN(evaluates);
    return test_failures != 0;
}
