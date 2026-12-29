#include "maximum_spell_damage.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, maximum_total_damage(INTS(1, 1, 3, 4)));
    CHECK_INT(13, maximum_total_damage(INTS(7, 1, 6, 6)));
    CHECK_INT(3000000000, maximum_total_damage(INTS(1000000000, 1000000000, 1000000000)));
    CHECK_INT(26, maximum_total_damage(INTS(5, 9, 2, 10, 2, 1, 6, 6, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
