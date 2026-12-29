#include "mirror_numbers.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(25, k_mirror(2, 5));
    CHECK_INT(499, k_mirror(3, 7));
    CHECK_INT(227, k_mirror(9, 9));
    CHECK_INT(20379000, k_mirror(7, 17));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
