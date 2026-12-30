//// h
/* Removes k of the digits so that the number becomes as small as possible. Returns it without zeros in front ("0" if empty). */
char *remove_k_digits(const char *num, int k);
//// v1
char *remove_k_digits(const char *num, int k) {
    char *digits = copy_str(num);
    int n = (int)strlen(num);
    for (; k > 0; k--, n--) {
        int i = 0;
        while (i + 1 < n && digits[i] <= digits[i + 1]) i++;
        memmove(digits + i, digits + i + 1, (size_t)(n - i)); /* with the '\0' at the end */
    }
    int zeros = 0;
    while (zeros < n - 1 && digits[zeros] == '0') zeros++;
    char *result = copy_str(n == 0 ? "0" : digits + zeros);
    free(digits);
    return result;
}
//// v2
char *remove_k_digits(const char *num, int k) {
    char *stack = xmalloc(strlen(num) + 1);
    int size = 0, start = 0;
    for (; *num; num++) {
        for (; k > 0 && size > 0 && stack[size - 1] > *num; k--) size--;
        stack[size++] = *num;
    }
    size -= k; /* the rest ascends, so its last digits are the largest */
    while (start < size - 1 && stack[start] == '0') start++;
    char *result = size == 0 ? copy_str("0") : copy_mem(stack + start, size - start);
    free(stack);
    return result;
}
//// test
TEST(smallest) {
    CHECK_STR_FREE("1219", remove_k_digits("1432219", 3));
    CHECK_STR_FREE("200", remove_k_digits("10200", 1));
    CHECK_STR_FREE("0", remove_k_digits("10", 2));
    CHECK_STR_FREE("11", remove_k_digits("112", 1));
    CHECK_STR_FREE("0", remove_k_digits("9", 1));
    CHECK_STR_FREE("123", remove_k_digits("123456", 3));
    CHECK_STR_FREE("0", remove_k_digits("100", 1));
    CHECK_STR_FREE("33", remove_k_digits("5337", 2));
}
