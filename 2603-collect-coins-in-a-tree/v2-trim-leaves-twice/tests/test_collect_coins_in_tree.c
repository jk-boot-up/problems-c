#include "collect_coins_in_tree.h"
#include "test.h"

TEST(examples) {
    int line[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}};
    int tree[][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {5, 6}, {5, 7}};
    CHECK_INT(2, collect_the_coins(INTS(1, 0, 0, 0, 0, 1), line));
    CHECK_INT(2, collect_the_coins(INTS(0, 0, 0, 1, 1, 0, 0, 1), tree));
    CHECK_INT(0, collect_the_coins(INTS(0), NULL));
    CHECK_INT(0, collect_the_coins(INTS(1, 1, 1), line));
    CHECK_INT(0, collect_the_coins(INTS(0, 0, 0), line));
    CHECK_INT(4, collect_the_coins(INTS(1, 0, 0, 0, 0, 0, 1), line));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
