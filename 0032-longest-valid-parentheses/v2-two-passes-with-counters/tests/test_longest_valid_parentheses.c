#include "longest_valid_parentheses.h"
#include "test.h"

TEST(lengths) {
    CHECK_INT(2, longest_valid_parentheses("(()"));
    CHECK_INT(4, longest_valid_parentheses(")()())"));
    CHECK_INT(0, longest_valid_parentheses(""));
    CHECK_INT(2, longest_valid_parentheses("()(()"));
    CHECK_INT(6, longest_valid_parentheses("()(())"));
}

int main(void) {
    RUN(lengths);
    return test_failures != 0;
}
