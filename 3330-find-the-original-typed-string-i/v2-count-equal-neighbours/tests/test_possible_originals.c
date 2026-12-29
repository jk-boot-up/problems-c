#include "possible_originals.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, possible_string_count("abbcccc"));
    CHECK_INT(1, possible_string_count("abcd"));
    CHECK_INT(4, possible_string_count("aaaa"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
