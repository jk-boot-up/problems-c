//// h
/*
 * As long as two neighbours have a common divisor above 1, they are replaced by their least common multiple. Returns the
 * final numbers, which do not depend on the order. The caller frees them.
 */
Vec replace_non_coprimes(const int *nums, int n);
//// v1
static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

Vec replace_non_coprimes(const int *nums, int n) {
    Vec list = vec_copy(nums, n);
    for (int i = 0; i + 1 < list.len; i++) {
        int divisor = gcd(list.data[i], list.data[i + 1]);
        if (divisor == 1) continue;
        list.data[i] = list.data[i] / divisor * list.data[i + 1];
        list.len--;
        memmove(list.data + i + 1, list.data + i + 2, (size_t)(list.len - i - 1) * sizeof *list.data);
        i = -1; /* start again */
    }
    return list;
}
//// v2
static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

Vec replace_non_coprimes(const int *nums, int n) {
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        while (stack.len > 0) {
            int divisor = gcd(vec_top(&stack), x);
            if (divisor == 1) break;
            x = vec_pop(&stack) / divisor * x;
        }
        vec_push(&stack, x);
    }
    return stack;
}
//// test
TEST(examples) {
    CHECK_VEC("[12,7,6]", replace_non_coprimes(INTS(6, 4, 3, 2, 7, 6, 2)));
    CHECK_VEC("[2,1,1,3]", replace_non_coprimes(INTS(2, 2, 1, 1, 3, 3, 3)));
    CHECK_VEC("[5]", replace_non_coprimes(INTS(5)));
    CHECK_VEC("[60]", replace_non_coprimes(INTS(4, 3, 5, 60)));
}
