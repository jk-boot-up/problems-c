//// h
/*
 * A strong password has 6 to 20 characters, a small letter, a capital letter, a digit, and no three equal characters in a
 * row. Returns the fewest characters to insert, delete or replace.
 */
int strong_password_checker(const char *password);
//// v1
int strong_password_checker(const char *password) {
    int n = (int)strlen(password), kinds = 0, replacements = 0;
    Heap runs = {0}; /* lengths of 3 and more; those with the smallest remainder modulo 3 on top */
    for (int i = 0, j; i < n; i = j) {
        unsigned char c = (unsigned char)password[i];
        kinds |= islower(c) ? 1 : isupper(c) ? 2 : isdigit(c) ? 4 : 0;
        for (j = i; password[j] == password[i];) j++;
        if (j - i >= 3) heap_push(&runs, (j - i) % 3, j - i, 0);
    }
    int missing = 3 - __builtin_popcount((unsigned)kinds), deletions = imax(0, n - 20);
    for (int k = 0; k < deletions && runs.len > 0; k++) {
        long long length = heap_pop(&runs).key2 - 1;
        if (length >= 3) heap_push(&runs, length % 3, length, 0);
    }
    while (runs.len > 0) replacements += (int)heap_pop(&runs).key2 / 3;
    heap_free(&runs);
    return n < 6 ? imax(6 - n, missing) : deletions + imax(replacements, missing);
}
//// v2
int strong_password_checker(const char *password) {
    int n = (int)strlen(password), lower = 1, upper = 1, digit = 1, replacements = 0;
    int runs[3] = {0}; /* runs of 3 and more, by length % 3 */
    for (int i = 0, j; i < n; i = j) {
        unsigned char c = (unsigned char)password[i];
        if (islower(c)) lower = 0;
        else if (isupper(c)) upper = 0;
        else if (isdigit(c)) digit = 0;
        for (j = i; password[j] == password[i];) j++;
        if (j - i < 3) continue;
        replacements += (j - i) / 3;
        runs[(j - i) % 3]++;
    }
    int missing = lower + upper + digit;
    if (n < 6) return imax(6 - n, missing);
    if (n <= 20) return imax(replacements, missing);
    int deletions = n - 20, left = deletions;
    for (int cost = 1; cost <= 2; cost++) { /* so many deletions save one replacement */
        int saved = imin(runs[cost - 1], left / cost);
        replacements -= saved;
        left -= saved * cost;
    }
    replacements = imax(0, replacements - left / 3);
    return deletions + imax(replacements, missing);
}
//// test
TEST(examples) {
    CHECK_INT(5, strong_password_checker("a"));
    CHECK_INT(3, strong_password_checker("aA1"));
    CHECK_INT(0, strong_password_checker("1337C0d3"));
    CHECK_INT(2, strong_password_checker("aaa111"));
    CHECK_INT(8, strong_password_checker("bbaaaaaaaaaaaaaaacccccc"));
}
