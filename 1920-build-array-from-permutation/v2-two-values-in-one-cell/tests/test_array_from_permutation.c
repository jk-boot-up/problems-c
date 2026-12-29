#include "array_from_permutation.h"
#include "test.h"

TEST(examples) {
    int a[] = {0, 2, 1, 5, 3, 4}, b[] = {5, 0, 1, 2, 3, 4}, c[] = {0};
    build_array(a, 6);
    CHECK_ARR(a, 6, 0, 1, 2, 4, 5, 3);
    build_array(b, 6);
    CHECK_ARR(b, 6, 4, 5, 0, 1, 2, 3);
    build_array(c, 1);
    CHECK_ARR(c, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
