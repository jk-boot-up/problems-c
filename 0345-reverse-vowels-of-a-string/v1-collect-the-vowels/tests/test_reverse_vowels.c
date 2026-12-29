#include "reverse_vowels.h"
#include "test.h"

TEST(reverses) {
    CHECK_STR_FREE("AceCreIm", reverse_vowels("IceCreAm"));
    CHECK_STR_FREE("leotcede", reverse_vowels("leetcode"));
    CHECK_STR_FREE("xyz", reverse_vowels("xyz"));
}

int main(void) {
    RUN(reverses);
    return test_failures != 0;
}
