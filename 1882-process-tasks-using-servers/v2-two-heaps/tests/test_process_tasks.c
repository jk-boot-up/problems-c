#include "process_tasks.h"
#include "test.h"

TEST(examples) {
    int out[7];
    assign_tasks(INTS(3, 3, 2), INTS(1, 2, 3, 2, 1, 2), out);
    CHECK_ARR(out, 6, 2, 2, 0, 2, 1, 2);
    assign_tasks(INTS(5, 1, 4, 3, 2), INTS(2, 1, 2, 4, 5, 2, 1), out);
    CHECK_ARR(out, 7, 1, 4, 1, 4, 1, 3, 2);
    assign_tasks(INTS(7), INTS(5, 5, 5), out);
    CHECK_ARR(out, 3, 0, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
