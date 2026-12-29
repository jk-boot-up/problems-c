#include "longest_fibonacci_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, len_longest_fib_subseq(INTS(1, 2, 3, 4, 5, 6, 7, 8)));
    CHECK_INT(3, len_longest_fib_subseq(INTS(1, 3, 7, 11, 12, 14, 18)));
    CHECK_INT(0, len_longest_fib_subseq(INTS(1, 2, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
