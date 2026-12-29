#include "sliding_puzzle.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{1, 2, 3}, {4, 0, 5}}, b[][3] = {{1, 2, 3}, {5, 4, 0}}, c[][3] = {{4, 1, 2}, {5, 0, 3}};
    int d[][3] = {{1, 2, 3}, {4, 5, 0}}, e[][3] = {{3, 2, 4}, {1, 5, 0}};
    CHECK_INT(1, sliding_puzzle(a));
    CHECK_INT(-1, sliding_puzzle(b));
    CHECK_INT(5, sliding_puzzle(c));
    CHECK_INT(0, sliding_puzzle(d));
    CHECK_INT(14, sliding_puzzle(e));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
