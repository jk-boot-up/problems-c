#include "pow_xn.h"

static double power(double x, long long e) {
    if (e == 0) return 1;
    double half = power(x, e / 2);
    return e % 2 == 0 ? half * half : half * half * x;
}

double my_pow(double x, int n) {
    long long e = n;
    return e < 0 ? 1 / power(x, -e) : power(x, e);
}
