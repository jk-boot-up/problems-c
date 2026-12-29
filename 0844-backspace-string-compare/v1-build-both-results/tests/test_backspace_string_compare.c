#include "backspace_string_compare.h"
#include "test.h"

TEST(compares) {
    CHECK(backspace_compare("ab#c", "ad#c"));
    CHECK(backspace_compare("ab##", "c#d#"));
    CHECK(!backspace_compare("a#c", "b"));
    CHECK(backspace_compare("bxj##tw", "bxo#j##tw"));
}

int main(void) {
    RUN(compares);
    return test_failures != 0;
}
