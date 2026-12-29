#include "collect_apples.h"
#include "test.h"

TEST(examples) {
    int tree[][2] = {{0, 1}, {0, 2}, {1, 4}, {1, 5}, {2, 3}, {2, 6}}, small[][2] = {{0, 2}, {0, 3}, {1, 2}};
    bool four[] = {false, false, true, false, true, true, false}, two[] = {false, false, true, false, false, true, false};
    bool none[7] = {false}, one[] = {false, true, false, false};
    CHECK_INT(8, min_time(7, tree, four));
    CHECK_INT(6, min_time(7, tree, two));
    CHECK_INT(0, min_time(7, tree, none));
    CHECK_INT(4, min_time(4, small, one));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
