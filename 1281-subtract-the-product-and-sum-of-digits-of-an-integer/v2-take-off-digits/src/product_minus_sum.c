#include "product_minus_sum.h"

int subtract_product_and_sum(int n) {
    int product = 1, sum = 0;
    for (; n > 0; n /= 10) {
        product *= n % 10;
        sum += n % 10;
    }
    return product - sum;
}
