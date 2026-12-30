#include "simplify_path.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

char *simplify_path(const char *path) {
    char *copy = copy_str(path); /* strtok writes into its input */
    char **stack = xmalloc((strlen(path) / 2 + 1) * sizeof *stack);
    int top = 0;
    for (char *part = strtok(copy, "/"); part; part = strtok(NULL, "/")) {
        if (strcmp(part, ".") == 0) continue;
        if (strcmp(part, "..") == 0) {
            if (top > 0) top--;
        } else {
            stack[top++] = part;
        }
    }
    StrBuf out = {0};
    if (top == 0) sb_char(&out, '/');
    for (int i = 0; i < top; i++) {
        sb_char(&out, '/');
        sb_str(&out, stack[i]);
    }
    free(stack);
    free(copy);
    return sb_take(&out);
}
