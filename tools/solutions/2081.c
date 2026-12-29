//// h
/* Returns the sum of the n smallest positive numbers that are palindromes in base 10 and in base k. */
long long k_mirror(int k, int n);
//// v1
static bool is_mirror(long long number, int base) {
    long long reversed = 0;
    for (long long rest = number; rest > 0; rest /= base) reversed = base * reversed + rest % base;
    return reversed == number;
}

long long k_mirror(int k, int n) {
    long long sum = 0;
    for (long long number = 1; n > 0; number++) {
        if (!is_mirror(number, 10) || !is_mirror(number, k)) continue;
        sum += number;
        n--;
    }
    return sum;
}
//// v2
static bool is_mirror(long long number, int base) {
    long long reversed = 0;
    for (long long rest = number; rest > 0; rest /= base) reversed = base * reversed + rest % base;
    return reversed == number;
}

long long k_mirror(int k, int n) {
    long long sum = 0;
    for (long long from = 1;; from *= 10) {
        for (int odd = 1; odd >= 0; odd--) { /* first the odd length, then the even one */
            for (long long half = from; half < 10 * from; half++) {
                long long number = half;
                for (long long rest = odd ? half / 10 : half; rest > 0; rest /= 10) number = 10 * number + rest % 10;
                if (!is_mirror(number, k)) continue;
                sum += number;
                if (--n == 0) return sum;
            }
        }
    }
}
//// test
TEST(examples) {
    CHECK_INT(25, k_mirror(2, 5));
    CHECK_INT(499, k_mirror(3, 7));
    CHECK_INT(227, k_mirror(9, 9));
    CHECK_INT(20379000, k_mirror(7, 17));
}
