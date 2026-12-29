#include "expression_add_operators.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

typedef struct {
    const char *num;
    int target;
    StrBuf expr;
    StrVec out;
} Search;

/* value: result of the expression so far; last: its last term, which a multiplication would change. */
static void dfs(Search *s, int pos, long long value, long long last) {
    const char *num = s->num;
    if (!num[pos]) {
        if (value == s->target) strvec_push(&s->out, copy_mem(s->expr.data, s->expr.len));
        return;
    }
    int length = s->expr.len;
    long long cur = 0;
    for (int i = pos; num[i]; i++) {
        if (i > pos && num[pos] == '0') break;
        cur = 10 * cur + num[i] - '0';
        for (const char *op = pos == 0 ? "+" : "+-*"; *op; op++) {
            if (pos > 0) sb_char(&s->expr, *op);
            sb_mem(&s->expr, num + pos, i - pos + 1);
            long long term = *op == '+' ? cur : *op == '-' ? -cur : last * cur;
            dfs(s, i + 1, *op == '*' ? value - last + term : value + term, term);
            s->expr.len = length;
        }
    }
}

StrVec add_operators(const char *num, int target) {
    Search s = {.num = num, .target = target};
    dfs(&s, 0, 0, 0);
    free(s.expr.data);
    return s.out;
}
