#include "sort_colors.h"
#include "test.h"

TEST(examples) {
    int a[] = {2, 0, 2, 1, 1, 0};
    sort_colors(a, 6);
    CHECK_ARR(a, 6, 0, 0, 1, 1, 2, 2);
    int b[] = {2, 0, 1};
    sort_colors(b, 3);
    CHECK_ARR(b, 3, 0, 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
