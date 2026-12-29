#include "longest_vowels_in_order.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(13, longest_beautiful_substring("aeiaaioaaaaeiiiiouuuooaauuaeiu"));
    CHECK_INT(5, longest_beautiful_substring("aeeeiiiioooauuuaeiou"));
    CHECK_INT(0, longest_beautiful_substring("a"));
    CHECK_INT(0, longest_beautiful_substring("eiou"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
