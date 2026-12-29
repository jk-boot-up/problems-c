#include "coin_change_ii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, change(5, INTS(1, 2, 5)));
    CHECK_INT(0, change(3, INTS(2)));
    CHECK_INT(1, change(10, INTS(10)));
    CHECK_INT(1, change(0, INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
