#include "car_pooling.h"
#include "test.h"

TEST(examples) {
    CHECK(!car_pooling(ROWS(3, {2, 1, 5}, {3, 3, 7}), 4));
    CHECK(car_pooling(ROWS(3, {2, 1, 5}, {3, 3, 7}), 5));
    CHECK(car_pooling(ROWS(3, {2, 1, 5}, {3, 5, 7}), 3));
    CHECK(car_pooling(ROWS(3, {3, 2, 7}, {3, 7, 9}, {8, 3, 9}), 11));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
