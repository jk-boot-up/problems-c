#include "task_scheduler.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, least_interval("AAABBB", 2));
    CHECK_INT(6, least_interval("ACABDB", 1));
    CHECK_INT(10, least_interval("AAABBB", 3));
    CHECK_INT(6, least_interval("AAABBB", 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
