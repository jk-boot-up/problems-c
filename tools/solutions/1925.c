//// h
/* Returns the number of triples (a, b, c) of numbers from 1 to n with a^2 + b^2 = c^2; (b, a, c) counts as another one. */
int count_triples(int n);
//// v1
int count_triples(int n) {
    int count = 0;
    for (int c = 1; c <= n; c++) {
        for (int a = 1, b = c - 1; a < b;) {
            int difference = a * a + b * b - c * c;
            if (difference == 0) count += 2;
            if (difference <= 0) a++;
            if (difference >= 0) b--;
        }
    }
    return count;
}
//// v2
int count_triples(int n) {
    int count = 0;
    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; a * a + b * b <= n * n; b++) {
            int c = (int)lround(sqrt(a * a + b * b));
            if (c * c == a * a + b * b) count += 2;
        }
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, count_triples(5));
    CHECK_INT(4, count_triples(10));
    CHECK_INT(0, count_triples(4));
    CHECK_INT(8, count_triples(15));
    CHECK_INT(330, count_triples(250));
}
