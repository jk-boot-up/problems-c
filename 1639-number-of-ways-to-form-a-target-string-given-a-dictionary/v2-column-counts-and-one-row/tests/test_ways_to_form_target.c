#include "ways_to_form_target.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, num_ways(STRS("acca", "bbbb", "caca"), "aba"));
    CHECK_INT(4, num_ways(STRS("abba", "baab"), "bab"));
    CHECK_INT(1, num_ways(STRS("abcd"), "abcd"));
    CHECK_INT(0, num_ways(STRS("ab"), "abc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
