#include "ways_to_split.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, ways_to_split_array(INTS(10, 4, -8, 7)));
    CHECK_INT(2, ways_to_split_array(INTS(2, 3, 1, 0)));
    CHECK_INT(0, ways_to_split_array(INTS(1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
