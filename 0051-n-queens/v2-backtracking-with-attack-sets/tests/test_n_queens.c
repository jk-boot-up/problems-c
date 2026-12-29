#include "n_queens.h"
#include "vec.h"
#include "test.h"

TEST(four) {
    CHECK_STRVEC("[.Q..\n...Q\nQ...\n..Q.,..Q.\nQ...\n...Q\n.Q..]", solve_n_queens(4));
}

TEST(counts) {
    StrVec one = solve_n_queens(1), eight = solve_n_queens(8);
    CHECK_INT(1, one.len);
    CHECK_INT(92, eight.len);
    strvec_free(&one);
    strvec_free(&eight);
}

int main(void) {
    RUN(four);
    RUN(counts);
    return test_failures != 0;
}
