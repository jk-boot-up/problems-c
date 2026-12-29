#include "min_add_parentheses.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_add_to_make_valid("())"));
    CHECK_INT(3, min_add_to_make_valid("((("));
    CHECK_INT(4, min_add_to_make_valid("()))(("));
    CHECK_INT(0, min_add_to_make_valid("(())"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
