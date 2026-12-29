#include "remove_invalid_parentheses.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC_ANY("[(())(),()()()]", remove_invalid_parentheses("()())()"));
    CHECK_STRVEC_ANY("[(a())(),(a)()()]", remove_invalid_parentheses("(a)())()"));
    CHECK_STRVEC_ANY("[]", remove_invalid_parentheses(")(")); /* one empty text */
    CHECK_STRVEC_ANY("[x]", remove_invalid_parentheses("x("));
    CHECK_STRVEC_ANY("[()]", remove_invalid_parentheses("()"));
    CHECK_STRVEC_ANY("[(())]", remove_invalid_parentheses("((())"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
