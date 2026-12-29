#include "kth_lexicographical.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, find_kth_number(13, 2));
    CHECK_INT(1, find_kth_number(1, 1));
    CHECK_INT(9, find_kth_number(13, 13));
    CHECK_INT(999999, find_kth_number(1000000, 1000000));
    CHECK_INT(17, find_kth_number(100, 10));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
