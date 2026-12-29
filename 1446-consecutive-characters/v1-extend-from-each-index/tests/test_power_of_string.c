#include "power_of_string.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_power("leetcode"));
    CHECK_INT(5, max_power("abbcccddddeeeeedcba"));
    CHECK_INT(1, max_power("j"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
