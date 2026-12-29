#include "count_vowel_substrings.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_vowel_substrings("aeiouu"));
    CHECK_INT(0, count_vowel_substrings("unicornarihan"));
    CHECK_INT(7, count_vowel_substrings("cuaieuouac"));
    CHECK_INT(0, count_vowel_substrings("aeio"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
