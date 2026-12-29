#include "maximum_gain.h"

#include <stdlib.h>

#include "util.h"

/* Removes the pair from the text as often as possible and returns how often. */
static int remove_pairs(char *text, const char *pair) {
    int size = 0, count = 0; /* text[0] to text[size - 1] is the stack */
    for (const char *c = text; *c; c++) {
        if (size > 0 && text[size - 1] == pair[0] && *c == pair[1]) {
            size--;
            count++;
        } else {
            text[size++] = *c;
        }
    }
    text[size] = '\0';
    return count;
}

int maximum_gain(const char *s, int x, int y) {
    char *text = copy_str(s);
    int gain = remove_pairs(text, x >= y ? "ab" : "ba") * imax(x, y);
    gain += remove_pairs(text, x >= y ? "ba" : "ab") * imin(x, y);
    free(text);
    return gain;
}
