#include "finish_all_jobs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, minimum_time_required(INTS(3, 2, 3), 3));
    CHECK_INT(11, minimum_time_required(INTS(1, 2, 4, 7, 8), 2));
    CHECK_INT(10, minimum_time_required(INTS(10), 1));
    CHECK_INT(12, minimum_time_required(INTS(5, 5, 4, 4, 4), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
