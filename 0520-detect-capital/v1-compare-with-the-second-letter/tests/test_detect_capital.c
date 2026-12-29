#include "detect_capital.h"
#include "test.h"

TEST(examples) {
    CHECK(detect_capital_use("USA"));
    CHECK(!detect_capital_use("FlaG"));
    CHECK(detect_capital_use("leetcode"));
    CHECK(detect_capital_use("Google"));
    CHECK(!detect_capital_use("mL"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
