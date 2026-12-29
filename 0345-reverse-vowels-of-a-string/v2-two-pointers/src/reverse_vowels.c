#include "reverse_vowels.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static bool is_vowel(char c) {
    return strchr("aeiouAEIOU", c) != NULL;
}

char *reverse_vowels(const char *s) {
    char *a = copy_str(s);
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) {
        if (!is_vowel(a[l])) {
            l++;
        } else if (!is_vowel(a[r])) {
            r--;
        } else {
            char t = a[l];
            a[l++] = a[r];
            a[r--] = t;
        }
    }
    return a;
}
