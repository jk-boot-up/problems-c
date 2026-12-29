#include "maximum_path_score.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(30, max_sum(INTS(2, 4, 5, 8, 10), INTS(4, 6, 8, 9)));
    CHECK_INT(109, max_sum(INTS(1, 3, 5, 7, 9), INTS(3, 5, 100)));
    CHECK_INT(40, max_sum(INTS(1, 2, 3, 4, 5), INTS(6, 7, 8, 9, 10)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
