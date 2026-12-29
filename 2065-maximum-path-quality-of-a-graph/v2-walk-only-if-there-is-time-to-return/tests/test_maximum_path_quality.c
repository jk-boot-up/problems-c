#include "maximum_path_quality.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(75, maximal_path_quality(INTS(0, 32, 10, 43), ROWS(3, {0, 1, 10}, {1, 2, 15}, {0, 3, 10}), 49));
    CHECK_INT(25, maximal_path_quality(INTS(5, 10, 15, 20), ROWS(3, {0, 1, 10}, {1, 2, 10}, {0, 3, 10}), 30));
    CHECK_INT(7, maximal_path_quality(INTS(1, 2, 3, 4), ROWS(3, {0, 1, 10}, {1, 2, 11}, {2, 3, 12}, {1, 3, 13}), 50));
    CHECK_INT(5, maximal_path_quality(INTS(5), NULL, 0, 10));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
