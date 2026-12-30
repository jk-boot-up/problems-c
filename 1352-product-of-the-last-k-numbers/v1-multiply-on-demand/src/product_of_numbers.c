#include "product_of_numbers.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct ProductOfNumbers {
    Vec numbers;
};

ProductOfNumbers *product_of_numbers_create(void) { return xcalloc(1, sizeof(ProductOfNumbers)); }

void product_of_numbers_add(ProductOfNumbers *p, int num) { vec_push(&p->numbers, num); }

int product_of_numbers_get(const ProductOfNumbers *p, int k) {
    int product = 1;
    for (int i = p->numbers.len - k; i < p->numbers.len; i++) product *= p->numbers.data[i];
    return product;
}

void product_of_numbers_free(ProductOfNumbers *p) {
    vec_free(&p->numbers);
    free(p);
}
