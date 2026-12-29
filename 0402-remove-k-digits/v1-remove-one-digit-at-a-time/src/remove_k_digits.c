#include "remove_k_digits.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *remove_k_digits(const char *num, int k) {
    char *digits = copy_str(num);
    int n = (int)strlen(num);
    for (; k > 0; k--, n--) {
        int i = 0;
        while (i + 1 < n && digits[i] <= digits[i + 1]) i++;
        memmove(digits + i, digits + i + 1, (size_t)(n - i)); /* with the '\0' at the end */
    }
    int zeros = 0;
    while (zeros < n - 1 && digits[zeros] == '0') zeros++;
    char *result = copy_str(n == 0 ? "0" : digits + zeros);
    free(digits);
    return result;
}
