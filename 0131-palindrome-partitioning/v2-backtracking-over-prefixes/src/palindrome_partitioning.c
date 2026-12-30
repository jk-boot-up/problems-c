#include "palindrome_partitioning.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

/* path holds the finished parts, len characters of it. */
static void backtrack(const char *s, int n, int start, char *path, int len, StrVec *out) {
    if (start == n) {
        strvec_push(out, copy_mem(path, len));
        return;
    }
    if (start > 0) path[len++] = '|';
    for (int end = start; end < n; end++) {
        path[len + end - start] = s[end];
        if (is_palindrome(s, start, end)) {
            backtrack(s, n, end + 1, path, len + end - start + 1, out);
        }
    }
}

StrVec partition(const char *s) {
    int n = (int)strlen(s);
    StrVec out = {0};
    char *path = xmalloc((size_t)(2 * n));
    backtrack(s, n, 0, path, 0, &out);
    free(path);
    return out;
}
