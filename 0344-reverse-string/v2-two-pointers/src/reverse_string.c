#include "reverse_string.h"

void reverse_string(char *s, int n) {
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        char t = s[l];
        s[l] = s[r];
        s[r] = t;
    }
}
