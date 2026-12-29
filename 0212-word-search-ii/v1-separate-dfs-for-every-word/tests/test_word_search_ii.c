#include "word_search_ii.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    CHECK_STRVEC_ANY("[eat,oath]", find_words(CGRID(4, "oaan", "etae", "ihkr", "iflv"), STRS("oath", "pea", "eat", "rain")));
}

TEST(cell_used_once) {
    CHECK_STRVEC("[]", find_words(CGRID(2, "ab", "cd"), STRS("abcb")));
}

TEST(duplicates_reported_once) {
    CHECK_STRVEC("[aa]", find_words(CGRID(2, "aa"), STRS("aa")));
}

int main(void) {
    RUN(example);
    RUN(cell_used_once);
    RUN(duplicates_reported_once);
    return test_failures != 0;
}
