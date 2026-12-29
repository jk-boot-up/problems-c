#include "reverse_string_two.h"

#include <string.h>

#include "util.h"

char *reverse_str(const char *s, int k) {
    char *text = copy_str(s);
    int n = (int)strlen(s);
    for (int from = 0; from < n; from += 2 * k) {
        for (int i = from, j = imin(from + k, n) - 1; i < j; i++, j--) {
            char t = text[i];
            text[i] = text[j];
            text[j] = t;
        }
    }
    return text;
}
