#include "grumpy_bookstore_owner.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, max_satisfied((int[]){1, 0, 1, 2, 1, 1, 7, 5}, (int[]){0, 1, 0, 1, 0, 1, 0, 1}, 8, 3));
    CHECK_INT(1, max_satisfied((int[]){1}, (int[]){0}, 1, 1));
    CHECK_INT(9, max_satisfied((int[]){4, 5}, (int[]){1, 1}, 2, 2));
    CHECK_INT(5, max_satisfied((int[]){4, 5}, (int[]){1, 1}, 2, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
