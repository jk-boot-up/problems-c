//// h
/*
 * Returns the largest odd number that is a substring of num, or "" if there is none; num has no leading zeros. The caller
 * frees it.
 */
char *largest_odd_number(const char *num);
//// v1
char *largest_odd_number(const char *num) {
    char *best = copy_str("");
    for (int i = 0; num[i]; i++) {
        if (num[i] == '0') continue;
        for (int j = i; num[j]; j++) {
            if ((num[j] - '0') % 2 == 0) continue;
            char *part = copy_mem(num + i, j + 1 - i);
            size_t length = strlen(part), longest = strlen(best);
            if (length > longest || (length == longest && strcmp(part, best) > 0)) {
                char *old = best;
                best = part;
                part = old;
            }
            free(part);
        }
    }
    return best;
}
//// v2
char *largest_odd_number(const char *num) {
    int end = (int)strlen(num);
    while (end > 0 && (num[end - 1] - '0') % 2 == 0) end--;
    return copy_mem(num, end);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("5", largest_odd_number("52"));
    CHECK_STR_FREE("", largest_odd_number("4206"));
    CHECK_STR_FREE("35427", largest_odd_number("35427"));
}
