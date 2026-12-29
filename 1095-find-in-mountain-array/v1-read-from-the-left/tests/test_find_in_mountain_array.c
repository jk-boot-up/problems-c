#include "find_in_mountain_array.h"
#include "test.h"

static const int *numbers;

static int get(int index) { return numbers[index]; }

static int find(int target, const int *mountain, int n) {
    numbers = mountain;
    return find_in_mountain_array(target, get, n);
}

TEST(examples) {
    CHECK_INT(2, find(3, INTS(1, 2, 3, 4, 5, 3, 1)));
    CHECK_INT(-1, find(3, INTS(0, 1, 2, 4, 2, 1)));
    CHECK_INT(3, find(9, INTS(1, 3, 5, 9, 2)));
    CHECK_INT(4, find(2, INTS(1, 3, 5, 9, 2)));
    CHECK_INT(0, find(1, INTS(1, 5, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
