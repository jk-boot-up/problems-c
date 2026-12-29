#include "city_with_fewest_neighbors.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_the_city(4, ROWS(3, {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}), 4));
    CHECK_INT(0, find_the_city(5, ROWS(3, {0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}), 2));
    CHECK_INT(2, find_the_city(3, ROWS(3, {0, 1, 1}), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
