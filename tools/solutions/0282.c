//// h
/*
 * Puts +, - or * between some of the at most 10 digits of num. Returns all expressions with the value target, in any order;
 * their numbers have no zeros in front.
 */
StrVec add_operators(const char *num, int target);
//// v1
/* Returns whether the expression has this value and no number with a zero in front. */
static bool hits(const char *text, int target) {
    long long sum = 0, product = 1;
    char before = '+';
    for (const char *c = text; *c;) {
        const char *start = c;
        long long number = 0;
        while (isdigit((unsigned char)*c)) number = 10 * number + *c++ - '0';
        if (c - start > 1 && *start == '0') return false;
        if (before == '*') {
            product *= number;
        } else {
            if (start > text) sum += product;
            product = before == '+' ? number : -number;
        }
        if (*c) before = *c++;
    }
    return sum + product == target;
}

static void build(const char *num, int i, StrBuf *text, int target, StrVec *out) {
    if (!num[i]) {
        text->data[text->len] = '\0';
        if (hits(text->data, target)) strvec_push(out, copy_str(text->data));
        return;
    }
    int length = text->len;
    for (const char *op = "_+-*"; *op; op++) { /* _ stands for no operator */
        if (*op != '_') sb_char(text, *op);
        sb_char(text, num[i]);
        build(num, i + 1, text, target, out);
        text->len = length;
    }
}

StrVec add_operators(const char *num, int target) {
    StrVec out = {0};
    StrBuf text = {0};
    sb_char(&text, num[0]);
    build(num, 1, &text, target, &out);
    free(text.data);
    return out;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[1*2*3,1+2+3]", add_operators("123", 6));
    CHECK_STRVEC_ANY("[2*3+2,2+3*2]", add_operators("232", 8));
    CHECK_STRVEC_ANY("[1*0+5,10-5]", add_operators("105", 5));
    CHECK_STRVEC_ANY("[0*0,0+0,0-0]", add_operators("00", 0));
    CHECK_STRVEC_ANY("[]", add_operators("3456237490", 9191));
}

TEST(big_number_without_overflow) {
    CHECK_STRVEC_ANY("[2147483647]", add_operators("2147483647", INT_MAX));
}
