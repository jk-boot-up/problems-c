#include "valid_parenthesis_string.h"
#include "test.h"

TEST(checks) {
    CHECK(check_valid_string("()"));
    CHECK(check_valid_string("(*)"));
    CHECK(check_valid_string("(*))"));
    CHECK(!check_valid_string(")("));
    CHECK(!check_valid_string("((*"));
    CHECK(check_valid_string("*"));
}

int main(void) {
    RUN(checks);
    return test_failures != 0;
}
