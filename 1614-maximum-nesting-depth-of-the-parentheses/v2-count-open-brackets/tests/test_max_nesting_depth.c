#include "max_nesting_depth.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_depth("(1+(2*3)+((8)/4))+1"));
    CHECK_INT(3, max_depth("(1)+((2))+(((3)))"));
    CHECK_INT(3, max_depth("()(())((()()))"));
    CHECK_INT(0, max_depth("1+2"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
