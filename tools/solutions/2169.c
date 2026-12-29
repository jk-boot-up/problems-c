//// h
/* One operation subtracts the smaller number from the larger one. Returns the number of operations until one is 0. */
int count_operations(int num1, int num2);
//// v1
int count_operations(int num1, int num2) {
    int operations = 0;
    for (; num1 > 0 && num2 > 0; operations++) {
        if (num1 >= num2) num1 -= num2; else num2 -= num1;
    }
    return operations;
}
//// v2
int count_operations(int num1, int num2) {
    int operations = 0;
    while (num1 > 0 && num2 > 0) {
        operations += num1 / num2;
        int rest = num1 % num2;
        num1 = num2;
        num2 = rest;
    }
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(3, count_operations(2, 3));
    CHECK_INT(1, count_operations(10, 10));
    CHECK_INT(0, count_operations(0, 5));
    CHECK_INT(100000, count_operations(100000, 1));
}
