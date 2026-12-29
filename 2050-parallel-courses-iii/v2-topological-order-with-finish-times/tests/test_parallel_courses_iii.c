#include "parallel_courses_iii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, minimum_time(3, ROWS(2, {1, 3}, {2, 3}), (int[]){3, 2, 5}));
    CHECK_INT(12, minimum_time(5, ROWS(2, {1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}), (int[]){1, 2, 3, 4, 5}));
    CHECK_INT(7, minimum_time(1, NULL, 0, (int[]){7}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
