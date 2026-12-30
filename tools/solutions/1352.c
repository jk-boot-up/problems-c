//// h
/* A list of numbers >= 0. Release it with product_of_numbers_free. */
typedef struct ProductOfNumbers ProductOfNumbers;

ProductOfNumbers *product_of_numbers_create(void);
void product_of_numbers_add(ProductOfNumbers *p, int num);
/* Returns the product of the last k numbers. All products of neighbouring numbers fit into an int. */
int product_of_numbers_get(const ProductOfNumbers *p, int k);
void product_of_numbers_free(ProductOfNumbers *p);
//// v1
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
//// v2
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
//// test
TEST(example) {
    ProductOfNumbers *p = product_of_numbers_create();
    int numbers[] = {3, 0, 2, 5, 4};
    for (int i = 0; i < 5; i++) product_of_numbers_add(p, numbers[i]);
    CHECK_INT(20, product_of_numbers_get(p, 2));
    CHECK_INT(40, product_of_numbers_get(p, 3));
    CHECK_INT(0, product_of_numbers_get(p, 4));
    product_of_numbers_add(p, 8);
    CHECK_INT(32, product_of_numbers_get(p, 2));
    product_of_numbers_free(p);
}
