#include "sort_by_bits.h"
#include "test.h"

TEST(examples) {
    int a[] = {0, 1, 2, 3, 4, 5, 6, 7, 8}, b[] = {1024, 512, 256, 128, 64, 32, 16, 8, 4, 2, 1}, c[] = {10000, 10000};
    sort_by_bits(a, 9);
    CHECK_ARR(a, 9, 0, 1, 2, 4, 8, 3, 5, 6, 7);
    sort_by_bits(b, 11);
    CHECK_ARR(b, 11, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024);
    sort_by_bits(c, 2);
    CHECK_ARR(c, 2, 10000, 10000);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
