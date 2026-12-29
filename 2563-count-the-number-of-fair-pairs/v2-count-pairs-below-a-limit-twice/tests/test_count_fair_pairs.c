#include "count_fair_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, count_fair_pairs(INTS(0, 1, 7, 4, 4, 5), 3, 6));
    CHECK_INT(1, count_fair_pairs(INTS(1, 7, 9, 2, 5), 11, 11));
    CHECK_INT(0, count_fair_pairs(INTS(3), 0, 10));
    CHECK_INT(3, count_fair_pairs(INTS(-1, -1, -1), -2, -2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
