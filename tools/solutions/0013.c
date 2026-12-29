//// h
/* Returns the value of a valid Roman numeral. */
int roman_to_int(const char *s);
//// v1
static int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        default: return 1000;
    }
}

int roman_to_int(const char *s) {
    int sum = 0;
    for (const char *c = s; *c; c++) sum += value(*c);
    if (strstr(s, "IV") || strstr(s, "IX")) sum -= 2;
    if (strstr(s, "XL") || strstr(s, "XC")) sum -= 20;
    if (strstr(s, "CD") || strstr(s, "CM")) sum -= 200;
    return sum;
}
//// v2
static int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0; /* the end of the string */
    }
}

int roman_to_int(const char *s) {
    int total = 0;
    for (; *s; s++) {
        int v = value(s[0]);
        if (v < value(s[1])) {
            total -= v;
        } else {
            total += v;
        }
    }
    return total;
}
//// test
TEST(converts) {
    CHECK_INT(3, roman_to_int("III"));
    CHECK_INT(58, roman_to_int("LVIII"));
    CHECK_INT(1994, roman_to_int("MCMXCIV"));
    CHECK_INT(4, roman_to_int("IV"));
    CHECK_INT(3999, roman_to_int("MMMCMXCIX"));
}
