#include "kth_largest_in_stream.h"
#include "test.h"

TEST(example) {
    KthLargest *s = kth_largest_create(3, INTS(4, 5, 8, 2));
    CHECK_INT(4, kth_largest_add(s, 3));
    CHECK_INT(5, kth_largest_add(s, 5));
    CHECK_INT(5, kth_largest_add(s, 10));
    CHECK_INT(8, kth_largest_add(s, 9));
    CHECK_INT(8, kth_largest_add(s, 4));
    kth_largest_free(s);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
