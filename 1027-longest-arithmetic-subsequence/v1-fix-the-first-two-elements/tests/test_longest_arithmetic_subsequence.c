#include "longest_arithmetic_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, longest_arith_seq_length(INTS(3, 6, 9, 12)));
    CHECK_INT(3, longest_arith_seq_length(INTS(9, 4, 7, 2, 10)));
    CHECK_INT(4, longest_arith_seq_length(INTS(20, 1, 15, 3, 10, 5, 8)));
    CHECK_INT(3, longest_arith_seq_length(INTS(5, 5, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
