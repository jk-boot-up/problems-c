#include "balanced_split.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, balanced_string_split("RLRRLLRLRL"));
    CHECK_INT(2, balanced_string_split("RLRRRLLRLL"));
    CHECK_INT(1, balanced_string_split("LLLLRRRR"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
