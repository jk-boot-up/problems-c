#include "kth_missing_positive.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(9, find_kth_positive(INTS(2, 3, 4, 7, 11), 5));
    CHECK_INT(6, find_kth_positive(INTS(1, 2, 3, 4), 2));
    CHECK_INT(1, find_kth_positive(INTS(5), 1));
    CHECK_INT(6, find_kth_positive(INTS(5), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
