#include "summary_ranges.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_STRVEC("[0->2,4->5,7]", summary_ranges(INTS(0, 1, 2, 4, 5, 7)));
}

TEST(example2) {
    CHECK_STRVEC("[0,2->4,6,8->9]", summary_ranges(INTS(0, 2, 3, 4, 6, 8, 9)));
}

TEST(empty) {
    CHECK_STRVEC("[]", summary_ranges(NULL, 0));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(empty);
    return test_failures != 0;
}
