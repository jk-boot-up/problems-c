#include "car_fleet.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, car_fleet(12, (int[]){10, 8, 0, 5, 3}, (int[]){2, 4, 1, 1, 3}, 5));
    CHECK_INT(1, car_fleet(10, (int[]){3}, (int[]){3}, 1));
    CHECK_INT(1, car_fleet(100, (int[]){0, 2, 4}, (int[]){4, 2, 1}, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
