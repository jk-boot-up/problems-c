#include "min_remove_to_make_valid.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Copies the text from its end to its beginning without the brackets that have no partner in front of them there. */
static char *pass(const char *text, char partner, char bracket) {
    int n = (int)strlen(text), open = 0;
    char *out = xmalloc((size_t)n + 1), *start = out + n;
    *start = '\0';
    for (int i = 0; i < n; i++) {
        if (text[i] == bracket && open == 0) continue;
        if (text[i] == partner) open++;
        if (text[i] == bracket) open--;
        *--start = text[i];
    }
    memmove(out, start, strlen(start) + 1);
    return out;
}

char *min_remove_to_make_valid(const char *s) {
    char *reversed = pass(s, '(', ')'), *result = pass(reversed, ')', '(');
    free(reversed);
    return result;
}
