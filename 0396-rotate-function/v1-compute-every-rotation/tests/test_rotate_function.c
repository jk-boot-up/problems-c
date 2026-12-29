#include "rotate_function.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(26, max_rotate_function(INTS(4, 3, 2, 6)));
    CHECK_INT(0, max_rotate_function(INTS(100)));
    CHECK_INT(-1, max_rotate_function(INTS(-1, -2)));
    CHECK_INT(330, max_rotate_function(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
