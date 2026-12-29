//// h
/*
 * Removes one of the copies of the digit, which occurs at least once, so that the number gets as large as possible. The
 * caller frees the result.
 */
char *remove_digit(const char *number, char digit);
//// v1
char *remove_digit(const char *number, char digit) {
    char *best = copy_str("");
    for (int i = 0; number[i]; i++) {
        if (number[i] != digit) continue;
        char *candidate = copy_str(number);
        strcpy(candidate + i, number + i + 1);
        if (strcmp(candidate, best) > 0) {
            free(best);
            best = candidate;
        } else {
            free(candidate);
        }
    }
    return best;
}
//// v2
char *remove_digit(const char *number, char digit) {
    int cut = 0;
    for (int i = 0; number[i]; i++) {
        if (number[i] != digit) continue;
        cut = i;
        if (number[i + 1] > digit) break;
    }
    char *result = copy_str(number);
    strcpy(result + cut, number + cut + 1);
    return result;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("12", remove_digit("123", '3'));
    CHECK_STR_FREE("231", remove_digit("1231", '1'));
    CHECK_STR_FREE("51", remove_digit("551", '5'));
    CHECK_STR_FREE("7353", remove_digit("73535", '5'));
}
