#include "strange_printer.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, strange_printer("aaabbb"));
    CHECK_INT(2, strange_printer("aba"));
    CHECK_INT(3, strange_printer("abcba"));
    CHECK_INT(1, strange_printer("zzzz"));
    CHECK_INT(5, strange_printer("abcabc"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
