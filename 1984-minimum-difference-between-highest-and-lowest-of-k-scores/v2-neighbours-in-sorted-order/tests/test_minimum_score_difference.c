#include "minimum_score_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, minimum_difference(INTS(90), 1));
    CHECK_INT(2, minimum_difference(INTS(9, 4, 1, 7), 2));
    CHECK_INT(5, minimum_difference(INTS(9, 4, 1, 7), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
