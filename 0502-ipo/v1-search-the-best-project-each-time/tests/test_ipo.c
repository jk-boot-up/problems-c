#include "ipo.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(4, find_maximized_capital(2, 0, (int[]){1, 2, 3}, (int[]){0, 1, 1}, 3));
}

TEST(example2) {
    CHECK_INT(6, find_maximized_capital(3, 0, (int[]){1, 2, 3}, (int[]){0, 1, 2}, 3));
}

TEST(cannot_start) {
    CHECK_INT(0, find_maximized_capital(1, 0, (int[]){1, 2, 3}, (int[]){1, 1, 2}, 3));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(cannot_start);
    return test_failures != 0;
}
