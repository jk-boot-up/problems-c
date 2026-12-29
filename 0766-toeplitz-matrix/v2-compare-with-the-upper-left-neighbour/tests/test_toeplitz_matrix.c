#include "toeplitz_matrix.h"
#include "test.h"

TEST(examples) {
    CHECK(is_toeplitz_matrix(GRID(4, {1, 2, 3, 4}, {5, 1, 2, 3}, {9, 5, 1, 2})));
    CHECK(!is_toeplitz_matrix(GRID(2, {1, 2}, {2, 2})));
    CHECK(is_toeplitz_matrix(GRID(1, {7})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
