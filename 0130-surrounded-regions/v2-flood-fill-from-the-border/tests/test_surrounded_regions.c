#include "surrounded_regions.h"
#include "test.h"

TEST(example) {
    char b[][5] = {"XXXX", "XOOX", "XXOX", "XOXX"};
    solve(4, 4, b);
    CHECK_STR("XXXX", b[0]);
    CHECK_STR("XXXX", b[1]);
    CHECK_STR("XXXX", b[2]);
    CHECK_STR("XOXX", b[3]);
}

TEST(border_connected) {
    char b[][4] = {"OOO", "OXO", "OOO"};
    solve(3, 3, b);
    CHECK_STR("OOO", b[0]);
    CHECK_STR("OXO", b[1]);
    CHECK_STR("OOO", b[2]);
}

TEST(single) {
    char b[][2] = {"X"};
    solve(1, 1, b);
    CHECK_STR("X", b[0]);
}

int main(void) {
    RUN(example);
    RUN(border_connected);
    RUN(single);
    return test_failures != 0;
}
