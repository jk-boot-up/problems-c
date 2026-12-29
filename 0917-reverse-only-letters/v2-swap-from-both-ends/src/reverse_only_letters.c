#include "reverse_only_letters.h"

#include <ctype.h>
#include <string.h>

#include "util.h"

char *reverse_only_letters(const char *s) {
    char *text = copy_str(s);
    for (int l = 0, r = (int)strlen(s) - 1; l < r;) {
        if (!isalpha((unsigned char)text[l])) {
            l++;
        } else if (!isalpha((unsigned char)text[r])) {
            r--;
        } else {
            char t = text[l];
            text[l++] = text[r];
            text[r--] = t;
        }
    }
    return text;
}
