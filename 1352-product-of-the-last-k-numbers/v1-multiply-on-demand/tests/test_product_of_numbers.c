#include "product_of_numbers.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    return test_failures != 0;
}
