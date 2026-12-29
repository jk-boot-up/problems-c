#include "maximize_greatness.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, maximize_greatness(INTS(1, 3, 5, 2, 1, 3, 1)));
    CHECK_INT(3, maximize_greatness(INTS(1, 2, 3, 4)));
    CHECK_INT(0, maximize_greatness(INTS(5, 5, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
