#include "shifting_letters.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("ace", shifting_letters("abc", ROWS(3, {0, 1, 0}, {1, 2, 1}, {0, 2, 1})));
    CHECK_STR_FREE("catz", shifting_letters("dztz", ROWS(3, {0, 0, 0}, {1, 1, 1})));
    CHECK_STR_FREE("za", shifting_letters("az", ROWS(3, {0, 0, 0}, {1, 1, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
