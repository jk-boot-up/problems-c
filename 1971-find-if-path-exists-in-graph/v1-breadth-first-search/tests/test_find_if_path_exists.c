#include "find_if_path_exists.h"
#include "test.h"

TEST(examples) {
    CHECK(valid_path(3, ROWS(2, {0, 1}, {1, 2}, {2, 0}), 0, 2));
    CHECK(!valid_path(6, ROWS(2, {0, 1}, {0, 2}, {3, 5}, {5, 4}, {4, 3}), 0, 5));
    CHECK(valid_path(1, NULL, 0, 0, 0));
    CHECK(valid_path(5, ROWS(2, {0, 4}, {4, 3}, {3, 1}), 0, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
