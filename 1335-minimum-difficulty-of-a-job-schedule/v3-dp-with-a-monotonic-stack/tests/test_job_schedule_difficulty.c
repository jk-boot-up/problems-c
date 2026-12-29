#include "job_schedule_difficulty.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, min_difficulty(INTS(6, 5, 4, 3, 2, 1), 2));
    CHECK_INT(-1, min_difficulty(INTS(9, 9, 9), 4));
    CHECK_INT(3, min_difficulty(INTS(1, 1, 1), 3));
    CHECK_INT(843, min_difficulty(INTS(11, 111, 22, 222, 33, 333, 44, 444), 6));
    CHECK_INT(15, min_difficulty(INTS(7, 1, 7, 1, 7, 1), 3));
    CHECK_INT(5, min_difficulty(INTS(5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
