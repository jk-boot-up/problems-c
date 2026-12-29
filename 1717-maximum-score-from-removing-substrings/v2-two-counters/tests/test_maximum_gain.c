#include "maximum_gain.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(19, maximum_gain("cdbcbbaaabab", 4, 5));
    CHECK_INT(20, maximum_gain("aabbaaxybbaabb", 5, 4));
    CHECK_INT(0, maximum_gain("aaa", 1, 1));
    CHECK_INT(7, maximum_gain("ab", 7, 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
