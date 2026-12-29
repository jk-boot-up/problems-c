#include "minimum_falling_path_sum.h"
#include "test.h"

TEST(examples) {
    int one[3][3] = {{2, 1, 3}, {6, 5, 4}, {7, 8, 9}}, two[2][2] = {{-19, 57}, {-40, -5}}, three[1][1] = {{7}};
    CHECK_INT(13, min_falling_path_sum(3, one));
    CHECK_INT(-59, min_falling_path_sum(2, two));
    CHECK_INT(7, min_falling_path_sum(1, three));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
