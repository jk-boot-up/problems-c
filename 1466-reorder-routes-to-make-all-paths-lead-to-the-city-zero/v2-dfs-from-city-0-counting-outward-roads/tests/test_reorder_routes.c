#include "reorder_routes.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_reorder(6, ROWS(2, {0, 1}, {1, 3}, {2, 3}, {4, 0}, {4, 5})));
    CHECK_INT(2, min_reorder(5, ROWS(2, {1, 0}, {1, 2}, {3, 2}, {3, 4})));
    CHECK_INT(0, min_reorder(3, ROWS(2, {1, 0}, {2, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
