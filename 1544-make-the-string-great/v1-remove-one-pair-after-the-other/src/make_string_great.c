#include "make_string_great.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *make_good(const char *s) {
    char *text = copy_str(s);
    int n = (int)strlen(text), i = 1;
    while (i < n) {
        if (abs(text[i] - text[i - 1]) == 'a' - 'A') {
            memmove(text + i - 1, text + i + 1, (size_t)(n - i)); /* with the '\0' at the end */
            n -= 2;
            i = 1;
        } else {
            i++;
        }
    }
    return text;
}
