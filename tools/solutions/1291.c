//// h
/* Returns all numbers from low to high whose digits each are one larger than the digit before, in ascending order. */
Vec sequential_digits(int low, int high);
//// v1
Vec sequential_digits(int low, int high) {
    Vec out = {0};
    for (int length = 2; length <= 9; length++) {
        for (int start = 1; start + length <= 10; start++) {
            int value = 0;
            for (int digit = start; digit < start + length; digit++) value = 10 * value + digit;
            if (value >= low && value <= high) vec_push(&out, value);
        }
    }
    return out;
}
//// v2
Vec sequential_digits(int low, int high) {
    Vec out = {0};
    int queue[45], head = 0, tail = 0; /* 9 + 8 + ... + 1 numbers in all */
    for (int digit = 1; digit <= 9; digit++) queue[tail++] = digit;
    while (head < tail) {
        int x = queue[head++], last = x % 10;
        if (x >= low && x <= high) vec_push(&out, x);
        if (last < 9) queue[tail++] = 10 * x + last + 1;
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[123,234]", sequential_digits(100, 300));
    CHECK_VEC("[1234,2345,3456,4567,5678,6789,12345]", sequential_digits(1000, 13000));
    CHECK_VEC("[]", sequential_digits(58, 66));
    Vec all = sequential_digits(10, 1000000000);
    CHECK_INT(36, all.len);
    vec_free(&all);
}
