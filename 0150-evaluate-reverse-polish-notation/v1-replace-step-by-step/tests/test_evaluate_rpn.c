#include "evaluate_rpn.h"
#include "test.h"

TEST(simple) {
    CHECK_INT(9, eval_rpn(STRS("2", "1", "+", "3", "*")));
}

TEST(division) {
    CHECK_INT(6, eval_rpn(STRS("4", "13", "5", "/", "+")));
}

TEST(longer) {
    CHECK_INT(22, eval_rpn(STRS("10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+")));
}

int main(void) {
    RUN(simple);
    RUN(division);
    RUN(longer);
    return test_failures != 0;
}
