#include "lucky_integer.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_lucky(INTS(2, 2, 3, 4)));
    CHECK_INT(3, find_lucky(INTS(1, 2, 2, 3, 3, 3)));
    CHECK_INT(-1, find_lucky(INTS(2, 2, 2, 3, 3)));
    CHECK_INT(-1, find_lucky(INTS(500)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
