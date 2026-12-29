//// h
/* num (at most 9999) consists of the digits 6 and 9. Returns the largest number after changing at most one digit. */
int maximum69_number(int num);
//// v1
int maximum69_number(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    char *six = strchr(digits, '6');
    if (six) *six = '9';
    return atoi(digits);
}
//// v2
int maximum69_number(int num) {
    int place = 0; /* value of the place of the first 6 */
    for (int p = 1, rest = num; rest > 0; p *= 10, rest /= 10) {
        if (rest % 10 == 6) place = p;
    }
    return num + 3 * place;
}
//// sub
**Library call.** `replaceFirst` changes only the leftmost 6. => **Library calls.** `snprintf` writes the digits, `strchr` finds the leftmost 6, and `atoi` reads the changed text.
//// test
TEST(examples) {
    CHECK_INT(9969, maximum69_number(9669));
    CHECK_INT(9999, maximum69_number(9996));
    CHECK_INT(9999, maximum69_number(9999));
    CHECK_INT(9, maximum69_number(6));
}
