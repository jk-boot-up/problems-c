#include "good_meals.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_pairs(INTS(1, 3, 5, 7, 9)));
    CHECK_INT(15, count_pairs(INTS(1, 1, 1, 3, 3, 3, 7)));
    CHECK_INT(1, count_pairs(INTS(0, 1)));
    CHECK_INT(1, count_pairs(INTS(1048576, 1048576)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
