#include "valid_parentheses.h"
#include "test.h"

TEST(checks) {
    CHECK(is_valid("()[]{}"));
    CHECK(!is_valid("(]"));
    CHECK(is_valid("([])"));
    CHECK(!is_valid("([)]"));
    CHECK(!is_valid("((("));
    CHECK(!is_valid(")"));
    CHECK(is_valid("{[]}"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
