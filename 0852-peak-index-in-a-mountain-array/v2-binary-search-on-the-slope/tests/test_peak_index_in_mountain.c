#include "peak_index_in_mountain.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, peak_index_in_mountain_array(INTS(0, 1, 0)));
    CHECK_INT(1, peak_index_in_mountain_array(INTS(0, 2, 1, 0)));
    CHECK_INT(4, peak_index_in_mountain_array(INTS(1, 3, 5, 7, 9, 4, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
