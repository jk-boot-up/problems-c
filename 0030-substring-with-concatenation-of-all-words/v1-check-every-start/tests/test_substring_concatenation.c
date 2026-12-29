#include "substring_concatenation.h"
#include "vec.h"
#include "test.h"

TEST(example1) {
    CHECK_VEC("[0,9]", find_substring("barfoothefoobarman", STRS("foo", "bar")));
}

TEST(duplicate_words_no_match) {
    CHECK_VEC("[]", find_substring("wordgoodgoodgoodbestword", STRS("word", "good", "best", "word")));
}

TEST(overlapping_matches) {
    CHECK_VEC("[6,9,12]", find_substring("barfoofoobarthefoobarman", STRS("bar", "foo", "the")));
}

TEST(repeated_word) {
    CHECK_VEC("[8]", find_substring("wordgoodgoodgoodbestword", STRS("word", "good", "best", "good")));
}

int main(void) {
    RUN(example1);
    RUN(duplicate_words_no_match);
    RUN(overlapping_matches);
    RUN(repeated_word);
    return test_failures != 0;
}
