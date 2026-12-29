#include "remove_outer_parentheses.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("()()()", remove_outer_parentheses("(()())(())"));
    CHECK_STR_FREE("()()()()(())", remove_outer_parentheses("(()())(())(()(()))"));
    CHECK_STR_FREE("", remove_outer_parentheses("()()"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
