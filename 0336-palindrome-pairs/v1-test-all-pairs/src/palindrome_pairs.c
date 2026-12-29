#include "palindrome_pairs.h"

#include <stdbool.h>
#include <string.h>

#include "vec.h"

static bool palindrome(const char *a, const char *b) {
    int left = (int)strlen(a), n = left + (int)strlen(b);
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        char x = i < left ? a[i] : b[i - left], y = j < left ? a[j] : b[j - left];
        if (x != y) return false;
    }
    return true;
}

Vec2 palindrome_pairs(char *const *words, int n) {
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && palindrome(words[i], words[j])) vec2_push(&out, vec_copy((int[]){i, j}, 2));
        }
    }
    return out;
}
