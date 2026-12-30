#include "product_of_numbers.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct ProductOfNumbers {
    Vec prefix; /* 1 and the products of all numbers since the last 0 */
};

ProductOfNumbers *product_of_numbers_create(void) {
    ProductOfNumbers *p = xcalloc(1, sizeof *p);
    vec_push(&p->prefix, 1);
    return p;
}

void product_of_numbers_add(ProductOfNumbers *p, int num) {
    if (num == 0) p->prefix.len = 1;
    else vec_push(&p->prefix, vec_top(&p->prefix) * num);
}

int product_of_numbers_get(const ProductOfNumbers *p, int k) {
    int last = p->prefix.len - 1;
    return k > last ? 0 : p->prefix.data[last] / p->prefix.data[last - k];
}

void product_of_numbers_free(ProductOfNumbers *p) {
    vec_free(&p->prefix);
    free(p);
}
