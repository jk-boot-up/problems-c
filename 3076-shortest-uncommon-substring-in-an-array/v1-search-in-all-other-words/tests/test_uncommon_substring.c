#include "uncommon_substring.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[ab,,ba,]", shortest_substrings(STRS("cab", "ad", "bad", "c")));
    CHECK_STRVEC("[,,abcd]", shortest_substrings(STRS("abc", "bcd", "abcd")));
    CHECK_STRVEC("[aa,b]", shortest_substrings(STRS("aa", "ab")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
