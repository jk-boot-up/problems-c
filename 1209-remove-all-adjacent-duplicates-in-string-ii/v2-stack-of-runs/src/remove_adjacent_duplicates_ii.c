#include "remove_adjacent_duplicates_ii.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

typedef struct {
    char letter;
    int count;
} Run;

char *remove_duplicates(const char *s, int k) {
    Run *stack = xmalloc((strlen(s) + 1) * sizeof *stack);
    int size = 0;
    for (; *s; s++) {
        if (size == 0 || stack[size - 1].letter != *s) stack[size++] = (Run){*s, 1};
        else if (++stack[size - 1].count == k) size--;
    }
    StrBuf out = {0};
    for (int i = 0; i < size; i++) {
        for (int c = 0; c < stack[i].count; c++) sb_char(&out, stack[i].letter);
    }
    free(stack);
    return sb_take(&out);
}
