#include "distinct_subsequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, distinct_subseq_ii("abc"));
    CHECK_INT(6, distinct_subseq_ii("aba"));
    CHECK_INT(3, distinct_subseq_ii("aaa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
