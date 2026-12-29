#include "power_range_products.h"
#include "test.h"

TEST(examples) {
    int out[3];
    product_queries(15, ROWS(2, {0, 1}, {2, 2}, {0, 3}), out);
    CHECK_ARR(out, 3, 2, 4, 64);
    product_queries(2, ROWS(2, {0, 0}), out);
    CHECK_ARR(out, 1, 2);
    product_queries(9, ROWS(2, {0, 1}), out);
    CHECK_ARR(out, 1, 8);
    product_queries(508562502, ROWS(2, {0, 10}), out);
    CHECK_ARR(out, 1, 162830473);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
