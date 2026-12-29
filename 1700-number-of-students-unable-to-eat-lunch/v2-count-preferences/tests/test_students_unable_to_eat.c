#include "students_unable_to_eat.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, count_students((int[]){1, 1, 0, 0}, (int[]){0, 1, 0, 1}, 4));
    CHECK_INT(3, count_students((int[]){1, 1, 1, 0, 0, 1}, (int[]){1, 0, 0, 0, 1, 1}, 6));
    CHECK_INT(1, count_students((int[]){0}, (int[]){1}, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
