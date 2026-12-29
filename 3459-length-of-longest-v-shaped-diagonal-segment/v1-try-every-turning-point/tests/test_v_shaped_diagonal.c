#include "v_shaped_diagonal.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, len_of_v_diagonal(GRID(5, {2, 2, 1, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 2})));
    CHECK_INT(4, len_of_v_diagonal(GRID(5, {2, 2, 2, 2, 2}, {2, 0, 2, 2, 0}, {2, 0, 1, 1, 0}, {1, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 2})));
    CHECK_INT(5, len_of_v_diagonal(GRID(5, {1, 2, 2, 2, 2}, {2, 2, 2, 2, 0}, {2, 0, 0, 0, 0}, {0, 0, 2, 2, 2},
                                        {2, 0, 0, 2, 0})));
    CHECK_INT(1, len_of_v_diagonal(GRID(1, {1})));
    CHECK_INT(0, len_of_v_diagonal(GRID(2, {2, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
