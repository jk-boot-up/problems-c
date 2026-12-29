//// h
/* Returns the product of the digits of n (n >= 1) minus their sum. */
int subtract_product_and_sum(int n);
//// v1
int subtract_product_and_sum(int n) {
    char digits[12];
    int product = 1, sum = 0;
    snprintf(digits, sizeof digits, "%d", n);
    for (const char *c = digits; *c; c++) {
        product *= *c - '0';
        sum += *c - '0';
    }
    return product - sum;
}
//// v2
int subtract_product_and_sum(int n) {
    int product = 1, sum = 0;
    for (; n > 0; n /= 10) {
        product *= n % 10;
        sum += n % 10;
    }
    return product - sum;
}
//// test
TEST(examples) {
    CHECK_INT(15, subtract_product_and_sum(234));
    CHECK_INT(21, subtract_product_and_sum(4421));
    CHECK_INT(0, subtract_product_and_sum(7));
    CHECK_INT(-1, subtract_product_and_sum(100000));
}
