#include "k_weakest_rows.h"
#include "test.h"

TEST(examples) {
    int out[3];
    k_weakest_rows(GRID(5, {1, 1, 0, 0, 0}, {1, 1, 1, 1, 0}, {1, 0, 0, 0, 0}, {1, 1, 0, 0, 0}, {1, 1, 1, 1, 1}), 3, out);
    CHECK_ARR(out, 3, 2, 0, 3);
    k_weakest_rows(GRID(4, {1, 0, 0, 0}, {1, 1, 1, 1}, {1, 0, 0, 0}, {1, 0, 0, 0}), 2, out);
    CHECK_ARR(out, 2, 0, 2);
    k_weakest_rows(GRID(2, {1, 1}, {0, 0}), 2, out);
    CHECK_ARR(out, 2, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
