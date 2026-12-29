#include "sqrt_x.h"

int my_sqrt(int x) {
    long long r = x;
    while (r * r > x) {
        r = (r + x / r) / 2;
    }
    return (int)r;
}
