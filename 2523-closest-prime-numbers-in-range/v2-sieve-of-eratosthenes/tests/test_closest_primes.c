#include "closest_primes.h"
#include "test.h"

TEST(examples) {
    int out[2];
    closest_primes(10, 19, out);
    CHECK_ARR(out, 2, 11, 13);
    closest_primes(4, 6, out);
    CHECK_ARR(out, 2, -1, -1);
    closest_primes(1, 1000000, out);
    CHECK_ARR(out, 2, 2, 3);
    closest_primes(19, 31, out);
    CHECK_ARR(out, 2, 29, 31);
    closest_primes(1, 1, out);
    CHECK_ARR(out, 2, -1, -1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
