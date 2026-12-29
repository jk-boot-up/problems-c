#include "delete_and_earn.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, delete_and_earn(INTS(3, 4, 2)));
    CHECK_INT(9, delete_and_earn(INTS(2, 2, 3, 3, 3, 4)));
    CHECK_INT(18, delete_and_earn(INTS(1, 1, 1, 2, 4, 5, 5, 5, 6)));
    CHECK_INT(1, delete_and_earn(INTS(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
