#include "remove_invalid_parentheses.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

static bool valid(const char *s) {
    int depth = 0;
    for (; *s; s++) {
        if (*s == '(') depth++;
        else if (*s == ')' && --depth < 0) return false;
    }
    return depth == 0;
}

/* open and close: how many '(' and ')' still have to be deleted, from index start on. */
static void dfs(const char *s, int start, int open, int close, StrVec *out) {
    if (open == 0 && close == 0) {
        if (valid(s)) strvec_push(out, copy_str(s));
        return;
    }
    int n = (int)strlen(s);
    for (int i = start; i < n && open + close <= n - i; i++) {
        if (i > start && s[i] == s[i - 1]) continue; /* the same result as before */
        bool left = s[i] == '(' && open > 0, right = s[i] == ')' && close > 0;
        if (!left && !right) continue;
        char *shorter = copy_str(s);
        memmove(shorter + i, shorter + i + 1, (size_t)(n - i));
        dfs(shorter, i, open - left, close - right, out);
        free(shorter);
    }
}

StrVec remove_invalid_parentheses(const char *s) {
    int open = 0, close = 0;
    for (const char *c = s; *c; c++) {
        if (*c == '(') open++;
        else if (*c == ')' && open > 0) open--;
        else if (*c == ')') close++;
    }
    StrVec out = {0};
    dfs(s, 0, open, close, &out);
    return out;
}
