#include "plus_one.h"

#include "vec.h"

Vec plus_one(const int *digits, int n) {
    Vec d = vec_copy(digits, n);
    for (int i = n - 1; i >= 0; i--) {
        if (d.data[i] < 9) {
            d.data[i]++;
            return d;
        }
        d.data[i] = 0;
    }
    vec_push(&d, 0); /* only nines: 999 + 1 = 1000 */
    d.data[0] = 1;
    return d;
}
