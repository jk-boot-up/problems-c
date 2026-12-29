#include "cherry_pickup.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{0, 1, -1}, {1, 0, -1}, {1, 1, 1}}, b[][3] = {{1, 1, -1}, {1, -1, 1}, {-1, 1, 1}}, c[][1] = {{1}};
    int d[][7] = {{1, 1, 1, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 1}, {1, 0, 0, 1, 0, 0, 0},
                  {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 1, 1, 1}};
    CHECK_INT(5, cherry_pickup(3, a));
    CHECK_INT(0, cherry_pickup(3, b));
    CHECK_INT(1, cherry_pickup(1, c));
    CHECK_INT(15, cherry_pickup(7, d));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
