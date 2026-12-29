#include "multiplication_table.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_kth_number(3, 3, 5));
    CHECK_INT(6, find_kth_number(2, 3, 6));
    CHECK_INT(1, find_kth_number(1, 1, 1));
    CHECK_INT(126, find_kth_number(42, 34, 401));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
