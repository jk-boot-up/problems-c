#include "parentheses_can_be_valid.h"
#include "test.h"

TEST(examples) {
    CHECK(can_be_valid("))()))", "010100"));
    CHECK(can_be_valid("()()", "0000"));
    CHECK(!can_be_valid(")", "0"));
    CHECK(can_be_valid("(((())(((())", "111111010111"));
    CHECK(!can_be_valid("))", "11"));
    CHECK(!can_be_valid("((", "11"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
