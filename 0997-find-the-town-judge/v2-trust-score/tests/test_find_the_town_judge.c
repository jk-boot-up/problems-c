#include "find_the_town_judge.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_judge(2, ROWS(2, {1, 2})));
    CHECK_INT(3, find_judge(3, ROWS(2, {1, 3}, {2, 3})));
    CHECK_INT(-1, find_judge(3, ROWS(2, {1, 3}, {2, 3}, {3, 1})));
    CHECK_INT(1, find_judge(1, NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
