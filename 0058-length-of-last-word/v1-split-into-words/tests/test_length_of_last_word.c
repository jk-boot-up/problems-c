#include "length_of_last_word.h"
#include "test.h"

TEST(simple) {
    CHECK_INT(5, length_of_last_word("Hello World"));
}

TEST(trailing_spaces) {
    CHECK_INT(4, length_of_last_word("   fly me   to   the moon  "));
}

TEST(single_word) {
    CHECK_INT(5, length_of_last_word("luffy"));
}

int main(void) {
    RUN(simple);
    RUN(trailing_spaces);
    RUN(single_word);
    return test_failures != 0;
}
