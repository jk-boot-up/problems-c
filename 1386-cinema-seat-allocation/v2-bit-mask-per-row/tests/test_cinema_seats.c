#include "cinema_seats.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_number_of_families(3, ROWS(2, {1, 2}, {1, 3}, {1, 8}, {2, 6}, {3, 1}, {3, 10})));
    CHECK_INT(2, max_number_of_families(2, ROWS(2, {2, 1}, {1, 8}, {2, 6})));
    CHECK_INT(4, max_number_of_families(4, ROWS(2, {4, 3}, {1, 4}, {4, 6}, {1, 7})));
    CHECK_INT(1999999999, max_number_of_families(1000000000, ROWS(2, {5, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
