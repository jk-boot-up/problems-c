#include "frequency_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(-1, max_difference("12233", 4));
    CHECK_INT(1, max_difference("1122211", 3));
    CHECK_INT(-1, max_difference("110", 3));
    CHECK_INT(1, max_difference("0012031220143", 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
