#include "count_good_numbers.h"

int count_good_numbers(long long n) {
    long long result = 1;
    for (long long i = 0; i < n; i++) result = result * (i % 2 == 0 ? 5 : 4) % 1000000007;
    return (int)result;
}
