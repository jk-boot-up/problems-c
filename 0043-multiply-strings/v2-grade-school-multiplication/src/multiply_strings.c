#include "multiply_strings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

char *multiply(const char *num1, const char *num2) {
    int m = (int)strlen(num1), n = (int)strlen(num2);
    int *pos = xcalloc((size_t)(m + n), sizeof *pos);
    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            int sum = (num1[i] - '0') * (num2[j] - '0') + pos[i + j + 1];
            pos[i + j + 1] = sum % 10;
            pos[i + j] += sum / 10;
        }
    }
    StrBuf out = {0};
    for (int i = 0; i < m + n; i++) {
        if (out.len > 0 || pos[i] != 0 || i == m + n - 1) sb_char(&out, (char)('0' + pos[i])); /* skip leading zeros */
    }
    free(pos);
    return sb_take(&out);
}
