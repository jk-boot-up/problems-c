#include "maximum_subarray.h"
#include "test.h"

TEST(classic) {
    CHECK_INT(6, max_sub_array(INTS(-2, 1, -3, 4, -1, 2, 1, -5, 4)));
}

TEST(all_negative) {
    CHECK_INT(-1, max_sub_array(INTS(-3, -1, -2)));
}

TEST(whole_array) {
    CHECK_INT(23, max_sub_array(INTS(5, 4, -1, 7, 8)));
}

int main(void) {
    RUN(classic);
    RUN(all_negative);
    RUN(whole_array);
    return test_failures != 0;
}
