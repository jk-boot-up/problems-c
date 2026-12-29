#include "positive_negative_count.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, maximum_count(INTS(-2, -1, -1, 1, 2, 3)));
    CHECK_INT(3, maximum_count(INTS(-3, -2, -1, 0, 0, 1, 2)));
    CHECK_INT(4, maximum_count(INTS(5, 20, 66, 1314)));
    CHECK_INT(0, maximum_count(INTS(0, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
