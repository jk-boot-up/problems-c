#include "max_running_time.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_run_time(2, INTS(3, 3, 3)));
    CHECK_INT(2, max_run_time(2, INTS(1, 1, 1, 1)));
    CHECK_INT(8, max_run_time(3, INTS(10, 10, 3, 5)));
    CHECK_INT(43, max_run_time(1, INTS(10, 10, 3, 5, 15)));
    CHECK_INT(1000000000, max_run_time(1, INTS(1000000000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
