#include "super_egg_drop.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, super_egg_drop(1, 2));
    CHECK_INT(3, super_egg_drop(2, 6));
    CHECK_INT(4, super_egg_drop(3, 14));
    CHECK_INT(14, super_egg_drop(2, 100));
    CHECK_INT(14, super_egg_drop(100, 10000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
