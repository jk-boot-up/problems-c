#include "matrix_rotation.h"
#include "test.h"

TEST(examples) {
    int a[][2] = {{0, 1}, {1, 0}}, b[][2] = {{1, 0}, {0, 1}}, c[][2] = {{0, 1}, {1, 1}};
    int d[][3] = {{0, 0, 0}, {0, 1, 0}, {1, 1, 1}}, e[][3] = {{1, 1, 1}, {0, 1, 0}, {0, 0, 0}};
    CHECK(find_rotation(2, a, b));
    CHECK(!find_rotation(2, c, b));
    CHECK(find_rotation(3, d, e));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
