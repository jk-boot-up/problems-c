#include "bulb_switcher.h"

#include <math.h>

int bulb_switch(int n) {
    int r = (int)sqrt(n);
    while ((long long)r * r > n) r--; /* correct a possible rounding error */
    while ((r + 1LL) * (r + 1) <= n) r++;
    return r;
}
