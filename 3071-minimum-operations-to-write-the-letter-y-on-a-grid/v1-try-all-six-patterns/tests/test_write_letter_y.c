#include "write_letter_y.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{1, 2, 2}, {1, 1, 0}, {0, 1, 0}}, b[][3] = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
    int c[][5] = {{0, 1, 0, 1, 0}, {2, 1, 0, 1, 2}, {2, 2, 2, 0, 1}, {2, 2, 2, 2, 2}, {2, 1, 2, 2, 2}};
    CHECK_INT(3, minimum_operations_to_write_y(3, a));
    CHECK_INT(12, minimum_operations_to_write_y(5, c));
    CHECK_INT(4, minimum_operations_to_write_y(3, b));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
