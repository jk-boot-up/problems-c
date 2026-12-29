#include "word_dictionary.h"
#include "test.h"

TEST(example) {
    WordDictionary *d = word_dictionary_create();
    word_dictionary_add_word(d, "bad");
    word_dictionary_add_word(d, "dad");
    word_dictionary_add_word(d, "mad");
    CHECK(!word_dictionary_search(d, "pad"));
    CHECK(word_dictionary_search(d, "bad"));
    CHECK(word_dictionary_search(d, ".ad"));
    CHECK(word_dictionary_search(d, "b.."));
    CHECK(!word_dictionary_search(d, "b."));
    CHECK(!word_dictionary_search(d, "...."));
    word_dictionary_free(d);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
