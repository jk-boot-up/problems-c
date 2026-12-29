#include "reorganize_string.h"
#include "test.h"

static void check_valid(const char *s) {
    char *out = reorganize_string(s);
    int count[128] = {0};
    CHECK_INT(strlen(s), strlen(out));
    for (int i = 0; s[i] && out[i]; i++) {
        count[(int)s[i]]++;
        count[(int)out[i]]--;
        CHECK(i == 0 || out[i] != out[i - 1]);
    }
    for (int c = 0; c < 128; c++) CHECK_INT(0, count[c]);
    free(out);
}

TEST(possible) {
    const char *texts[] = {"aab", "a", "ab", "aabb", "vvvlo", "bfrbs", "aaabbbccc", "zzzzaaabc", "abbabbaaab"};
    for (int i = 0; i < 9; i++) check_valid(texts[i]);
}

TEST(impossible) {
    CHECK_STR_FREE("", reorganize_string("aaab"));
    CHECK_STR_FREE("", reorganize_string("aa"));
}

int main(void) {
    RUN(possible);
    RUN(impossible);
    return test_failures != 0;
}
