#include "kth_largest.h"
#include "util.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, find_kth_largest(INTS(3, 2, 1, 5, 6, 4), 2));
    CHECK_INT(4, find_kth_largest(INTS(3, 2, 3, 1, 2, 4, 5, 5, 6), 4));
}

TEST(duplicates) {
    CHECK_INT(1, find_kth_largest(INTS(1, 1, 1, 1), 3));
}

TEST(random_against_sort) {
    int a[2000], sorted[2000], ks[] = {1, 7, 1000, 2000};
    srand(3);
    for (int i = 0; i < 2000; i++) a[i] = sorted[i] = rand() % 200 - 100;
    sort_ints(sorted, 2000);
    for (int i = 0; i < 4; i++) CHECK_INT(sorted[2000 - ks[i]], find_kth_largest(a, 2000, ks[i]));
}

int main(void) {
    RUN(examples);
    RUN(duplicates);
    RUN(random_against_sort);
    return test_failures != 0;
}
