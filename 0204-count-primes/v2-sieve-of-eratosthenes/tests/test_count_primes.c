#include "count_primes.h"
#include "test.h"

TEST(counts) {
    int cases[][2] = {{0, 0}, {1, 0}, {2, 0}, {3, 1}, {10, 4}, {11, 4}, {12, 5}, {100, 25}, {10000, 1229}};
    for (int i = 0; i < 9; i++) CHECK_INT(cases[i][1], count_primes(cases[i][0]));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
