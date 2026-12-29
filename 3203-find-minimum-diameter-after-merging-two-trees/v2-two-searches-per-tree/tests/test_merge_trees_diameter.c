#include "merge_trees_diameter.h"
#include "test.h"

TEST(examples) {
    int eight[][2] = {{0, 1}, {0, 2}, {0, 3}, {2, 4}, {2, 5}, {3, 6}, {2, 7}};
    CHECK_INT(3, minimum_diameter_after_merge(ROWS(2, {0, 1}, {0, 2}, {0, 3}), ROWS(2, {0, 1})));
    CHECK_INT(5, minimum_diameter_after_merge(eight, 7, eight, 7));
    CHECK_INT(1, minimum_diameter_after_merge(NULL, 0, NULL, 0));
    CHECK_INT(5, minimum_diameter_after_merge(ROWS(2, {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}), NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
