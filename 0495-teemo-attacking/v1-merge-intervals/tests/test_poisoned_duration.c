#include "poisoned_duration.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, find_poisoned_duration(INTS(1, 4), 2));
    CHECK_INT(3, find_poisoned_duration(INTS(1, 2), 2));
    CHECK_INT(0, find_poisoned_duration(INTS(1, 2), 0));
    CHECK_INT(5, find_poisoned_duration(INTS(3), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
