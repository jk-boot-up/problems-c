#include "ways_to_make_fair.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, ways_to_make_fair(INTS(2, 1, 6, 4)));
    CHECK_INT(3, ways_to_make_fair(INTS(1, 1, 1)));
    CHECK_INT(0, ways_to_make_fair(INTS(1, 2, 3)));
    CHECK_INT(1, ways_to_make_fair(INTS(5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
