#include "third_maximum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, third_max(INTS(3, 2, 1)));
    CHECK_INT(2, third_max(INTS(1, 2)));
    CHECK_INT(1, third_max(INTS(2, 2, 3, 1)));
    CHECK_INT(INT_MIN, third_max(INTS(1, 2, INT_MIN)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
