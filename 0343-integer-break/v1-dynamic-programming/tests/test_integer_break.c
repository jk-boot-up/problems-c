#include "integer_break.h"
#include "test.h"

TEST(products) {
    int cases[][2] = {{2, 1}, {3, 2}, {4, 4}, {5, 6}, {6, 9}, {7, 12}, {8, 18}, {10, 36}, {58, 1549681956}};
    for (int i = 0; i < 9; i++) CHECK_INT(cases[i][1], integer_break(cases[i][0]));
}

int main(void) {
    RUN(products);
    return test_failures != 0;
}
