#include "valid_word.h"
#include "test.h"

TEST(examples) {
    CHECK(is_valid("234Adas"));
    CHECK(!is_valid("b3"));
    CHECK(!is_valid("a3$e"));
    CHECK(!is_valid("aei"));
    CHECK(!is_valid("123"));
    CHECK(is_valid("UuE6b"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
