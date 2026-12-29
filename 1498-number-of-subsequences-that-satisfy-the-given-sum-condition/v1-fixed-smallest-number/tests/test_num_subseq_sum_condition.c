#include "num_subseq_sum_condition.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, num_subseq(INTS(3, 5, 6, 7), 9));
    CHECK_INT(6, num_subseq(INTS(3, 3, 6, 8), 10));
    CHECK_INT(61, num_subseq(INTS(2, 3, 3, 4, 6, 7), 12));
    CHECK_INT(0, num_subseq(INTS(5), 9));
}

TEST(large_result_is_reduced) {
    int ones[100];
    long long expected = 1;
    for (int i = 0; i < 100; i++) {
        ones[i] = 1;
        expected = expected * 2 % 1000000007;
    }
    CHECK_INT(expected - 1, num_subseq(ones, 100, 2));
}

int main(void) {
    RUN(examples);
    RUN(large_result_is_reduced);
    return test_failures != 0;
}
