#include "task_scheduler_in_order.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(9, task_scheduler_ii(INTS(1, 2, 1, 2, 3, 1), 3));
    CHECK_INT(6, task_scheduler_ii(INTS(5, 8, 8, 5), 2));
    CHECK_INT(3, task_scheduler_ii(INTS(1, 2, 3), 1));
    CHECK_INT(7, task_scheduler_ii(INTS(4, 4, 4), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
