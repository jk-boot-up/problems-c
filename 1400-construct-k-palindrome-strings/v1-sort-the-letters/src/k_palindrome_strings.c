#include "k_palindrome_strings.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

bool can_construct(const char *s, int k) {
    int n = (int)strlen(s), odd = 0;
    char *letters = copy_str(s);
    qsort(letters, (size_t)n, 1, cmp_char);
    for (int i = 0, j = 0; i < n; i = j) {
        while (letters[j] == letters[i]) j++;
        odd += (j - i) % 2;
    }
    free(letters);
    return odd <= k && k <= n;
}
