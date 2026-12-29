#include "strong_password.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, strong_password_checker("a"));
    CHECK_INT(3, strong_password_checker("aA1"));
    CHECK_INT(0, strong_password_checker("1337C0d3"));
    CHECK_INT(2, strong_password_checker("aaa111"));
    CHECK_INT(8, strong_password_checker("bbaaaaaaaaaaaaaaacccccc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
