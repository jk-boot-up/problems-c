#include "relative_sort_array.h"
#include "test.h"

TEST(examples) {
    int a[] = {2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19}, b[] = {28, 6, 22, 8, 44, 17}, c[] = {3, 1, 5};
    relative_sort_array(a, 11, INTS(2, 1, 4, 3, 9, 6));
    CHECK_ARR(a, 11, 2, 2, 2, 1, 4, 3, 3, 9, 6, 7, 19);
    relative_sort_array(b, 6, INTS(22, 28, 8, 6));
    CHECK_ARR(b, 6, 22, 28, 8, 6, 17, 44);
    relative_sort_array(c, 3, INTS(5));
    CHECK_ARR(c, 3, 5, 1, 3);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
