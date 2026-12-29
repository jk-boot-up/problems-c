#include "maximum_balloons.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(1, max_number_of_balloons("nlaebolko"));
    CHECK_INT(2, max_number_of_balloons("loonbalxballpoon"));
    CHECK_INT(0, max_number_of_balloons("leetcode"));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
