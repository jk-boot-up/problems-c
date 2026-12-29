#include "substring_beauty.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, beauty_sum("aabcb"));
    CHECK_INT(17, beauty_sum("aabcbaa"));
    CHECK_INT(0, beauty_sum("abc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
