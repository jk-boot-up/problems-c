#include "first_unique_character.h"
#include "test.h"

TEST(finds) {
    CHECK_INT(0, first_uniq_char("leetcode"));
    CHECK_INT(2, first_uniq_char("loveleetcode"));
    CHECK_INT(-1, first_uniq_char("aabb"));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
