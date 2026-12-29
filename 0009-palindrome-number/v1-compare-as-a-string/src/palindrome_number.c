#include "palindrome_number.h"

#include <stdbool.h>
#include <stdio.h>

bool is_palindrome(int x) {
    char s[12];
    int n = snprintf(s, sizeof s, "%d", x);
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}
