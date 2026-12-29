//// h
/* Returns num1 + num2, which must fit into an int. */
int sum(int num1, int num2);
//// v1
int sum(int num1, int num2) {
    unsigned a = (unsigned)num1, b = (unsigned)num2;
    while (b != 0) {
        unsigned carry = (a & b) << 1;
        a ^= b;
        b = carry;
    }
    return (int)a;
}
//// v2
int sum(int num1, int num2) {
    return num1 + num2;
}
//// test
TEST(examples) {
    CHECK_INT(17, sum(12, 5));
    CHECK_INT(-6, sum(-10, 4));
    CHECK_INT(0, sum(-7, 7));
    CHECK_INT(-200, sum(-100, -100));
}
