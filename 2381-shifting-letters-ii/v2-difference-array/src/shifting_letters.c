#include "shifting_letters.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *shifting_letters(const char *s, int (*shifts)[3], int count) {
    char *text = copy_str(s);
    int *change = xcalloc(strlen(s) + 1, sizeof *change), shift = 0;
    for (int q = 0; q < count; q++) {
        int by = shifts[q][2] == 1 ? 1 : -1;
        change[shifts[q][0]] += by;
        change[shifts[q][1] + 1] -= by;
    }
    for (int i = 0; text[i]; i++) {
        shift += change[i];
        text[i] = (char)('a' + ((text[i] - 'a' + shift) % 26 + 26) % 26); /* % can be negative */
    }
    free(change);
    return text;
}
