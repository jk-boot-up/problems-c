#include "n_queens_ii.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(1, total_n_queens(1));
    CHECK_INT(0, total_n_queens(2));
    CHECK_INT(0, total_n_queens(3));
    CHECK_INT(2, total_n_queens(4));
    CHECK_INT(10, total_n_queens(5));
    CHECK_INT(92, total_n_queens(8));
    CHECK_INT(352, total_n_queens(9));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
