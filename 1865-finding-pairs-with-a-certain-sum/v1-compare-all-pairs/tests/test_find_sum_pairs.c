#include "find_sum_pairs.h"
#include "test.h"

TEST(examples) {
    FindSumPairs *p = find_sum_pairs_create(INTS(1, 1, 2, 2, 2, 3), INTS(1, 4, 5, 2, 5, 4));
    CHECK_INT(8, find_sum_pairs_count(p, 7));
    find_sum_pairs_add(p, 3, 2);
    CHECK_INT(2, find_sum_pairs_count(p, 8));
    CHECK_INT(1, find_sum_pairs_count(p, 4));
    find_sum_pairs_add(p, 0, 1);
    find_sum_pairs_add(p, 1, 1);
    CHECK_INT(11, find_sum_pairs_count(p, 7));
    find_sum_pairs_free(p);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
