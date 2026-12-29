#include "special_array.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, special_array(INTS(3, 5)));
    CHECK_INT(-1, special_array(INTS(0, 0)));
    CHECK_INT(3, special_array(INTS(0, 4, 3, 0, 4)));
    CHECK_INT(-1, special_array(INTS(3, 6, 7, 7, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
