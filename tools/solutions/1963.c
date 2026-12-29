//// h
/* s has equally many '[' and ']'. Returns the fewest swaps of two brackets that make it balanced. */
int min_swaps(const char *s);
//// v1
int min_swaps(const char *s) {
    char *text = copy_str(s);
    int n = (int)strlen(s), swaps = 0, balance = 0, right = n - 1;
    for (int i = 0; i < n; i++) {
        balance += text[i] == '[' ? 1 : -1;
        if (balance >= 0) continue;
        while (text[right] != '[') right--;
        text[i] = '[';
        text[right] = ']';
        swaps++;
        balance = 1;
    }
    free(text);
    return swaps;
}
//// v2
int min_swaps(const char *s) {
    int open = 0, unmatched = 0;
    for (; *s; s++) {
        if (*s == '[') open++;
        else if (open > 0) open--;
        else unmatched++;
    }
    return (unmatched + 1) / 2;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_swaps("][]["));
    CHECK_INT(2, min_swaps("]]][[["));
    CHECK_INT(0, min_swaps("[]"));
    CHECK_INT(1, min_swaps("]][["));
}
