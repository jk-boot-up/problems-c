//// h
/* Returns the fewest numbers that consist only of the digits 0 and 1 and have the sum n, given as text. */
int min_partitions(const char *n);
//// v1
int min_partitions(const char *n) {
    char *digits = copy_str(n);
    int count = -1;
    for (bool changed = true; changed; count++) {
        changed = false;
        for (char *d = digits; *d; d++) {
            if (*d == '0') continue;
            --*d;
            changed = true;
        }
    }
    free(digits);
    return count;
}
//// v2
int min_partitions(const char *n) {
    int largest = 0;
    for (; *n; n++) largest = imax(largest, *n - '0');
    return largest;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_partitions("32"));
    CHECK_INT(8, min_partitions("82734"));
    CHECK_INT(9, min_partitions("27346209830709182346"));
}
