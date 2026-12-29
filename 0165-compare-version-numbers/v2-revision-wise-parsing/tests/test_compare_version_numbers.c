#include "compare_version_numbers.h"
#include "test.h"

TEST(compares) {
    CHECK_INT(-1, compare_version("1.2", "1.10"));
    CHECK_INT(0, compare_version("1.01", "1.001"));
    CHECK_INT(0, compare_version("1.0", "1.0.0.0"));
    CHECK_INT(-1, compare_version("0.1", "1.1"));
    CHECK_INT(1, compare_version("1.0.1", "1"));
}

int main(void) {
    RUN(compares);
    return test_failures != 0;
}
