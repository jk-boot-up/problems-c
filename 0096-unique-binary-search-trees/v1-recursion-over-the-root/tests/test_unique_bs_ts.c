#include "unique_bs_ts.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(1, num_trees(1));
    CHECK_INT(2, num_trees(2));
    CHECK_INT(5, num_trees(3));
    CHECK_INT(14, num_trees(4));
    CHECK_INT(1767263190, num_trees(19));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
