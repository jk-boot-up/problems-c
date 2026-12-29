#include "maximum_or.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(30, maximum_or(INTS(12, 9), 1));
    CHECK_INT(35, maximum_or(INTS(8, 1, 2), 2));
    CHECK_INT(32768000000000, maximum_or(INTS(1000000000), 15));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
