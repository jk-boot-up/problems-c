#include "contain_virus.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, contain_virus(GRID(8, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 1},
                                     {0, 0, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(4, contain_virus(GRID(3, {1, 1, 1}, {1, 0, 1}, {1, 1, 1})));
    CHECK_INT(13, contain_virus(GRID(9, {1, 1, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 1, 0, 1, 1, 1, 1, 1},
                                     {1, 1, 1, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(0, contain_virus(GRID(1, {1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
