#include "simplify_path.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *simplify_path(const char *path) {
    int end = (int)strlen(path), skip = 0;
    char *out = xmalloc((size_t)end + 2), *front = out + end + 1; /* filled from the right */
    *front = '\0';
    while (end > 0) {
        int start = end;
        while (start > 0 && path[start - 1] != '/') start--;
        const char *part = path + start;
        int len = end - start;
        end = start - 1; /* step over the slash */
        if (len == 0 || (len == 1 && part[0] == '.')) continue;
        if (len == 2 && part[0] == '.' && part[1] == '.') {
            skip++;
        } else if (skip > 0) {
            skip--;
        } else {
            front -= len;
            memcpy(front, part, (size_t)len);
            *--front = '/';
        }
    }
    if (*front == '\0') *--front = '/';
    memmove(out, front, strlen(front) + 1);
    return out;
}
