#include "equal_elements_by_steps.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_moves2(INTS(1, 2, 3)));
    CHECK_INT(16, min_moves2(INTS(1, 10, 2, 9)));
    CHECK_INT(0, min_moves2(INTS(5)));
    CHECK_INT(14, min_moves2(INTS(1, 0, 0, 8, 6)));
}

TEST(many_numbers) {
    int nums[501];
    for (int i = 0; i < 501; i++) nums[i] = i * 7 % 501; /* all numbers from 0 to 500 */
    CHECK_INT(250 * 251, min_moves2(nums, 501));
}

int main(void) {
    RUN(examples);
    RUN(many_numbers);
    return test_failures != 0;
}
