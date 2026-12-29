#include "common_characters.h"
#include "util.h"
#include "test.h"

/* Returns the common letters in alphabetical order. */
static char *solve(char *const *words, int n) {
    char *out = common_chars(words, n);
    qsort(out, strlen(out), 1, cmp_char);
    return out;
}

TEST(examples) {
    CHECK_STR_FREE("ell", solve(STRS("bella", "label", "roller")));
    CHECK_STR_FREE("co", solve(STRS("cool", "lock", "cook")));
    CHECK_STR_FREE("", solve(STRS("a", "b")));
    CHECK_STR_FREE("aab", solve(STRS("aab")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
