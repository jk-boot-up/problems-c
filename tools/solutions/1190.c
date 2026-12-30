//// h
/* Reverses the text in each pair of parentheses, from the inside out, and drops the parentheses. The caller frees the result. */
char *reverse_parentheses(const char *s);
//// v1
char *reverse_parentheses(const char *s) {
    size_t n = strlen(s);
    char *out = xmalloc(n + 1);
    int *starts = xmalloc((n + 1) * sizeof *starts), open = 0, size = 0; /* size of out at each open '(' */
    for (; *s; s++) {
        if (*s == '(') {
            starts[open++] = size;
        } else if (*s == ')') {
            for (int i = starts[--open], j = size - 1; i < j; i++, j--) {
                char t = out[i];
                out[i] = out[j];
                out[j] = t;
            }
        } else {
            out[size++] = *s;
        }
    }
    out[size] = '\0';
    free(starts);
    return out;
}
//// v2
char *reverse_parentheses(const char *s) {
    int n = (int)strlen(s), size = 0;
    int *partner = xmalloc(((size_t)n + 1) * sizeof *partner), *open = xmalloc(((size_t)n + 1) * sizeof *open), depth = 0;
    char *out = xmalloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') open[depth++] = i;
        if (s[i] == ')') {
            partner[i] = open[--depth];
            partner[partner[i]] = i;
        }
    }
    for (int i = 0, step = 1; i < n; i += step) {
        if (s[i] == '(' || s[i] == ')') { /* jump to the other one and walk the other way */
            i = partner[i];
            step = -step;
        } else {
            out[size++] = s[i];
        }
    }
    out[size] = '\0';
    free(partner);
    free(open);
    return out;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("dcba", reverse_parentheses("(abcd)"));
    CHECK_STR_FREE("iloveu", reverse_parentheses("(u(love)i)"));
    CHECK_STR_FREE("leetcode", reverse_parentheses("(ed(et(oc))el)"));
    CHECK_STR_FREE("abc", reverse_parentheses("abc"));
    CHECK_STR_FREE("abfedcg", reverse_parentheses("ab(cdef)g"));
}
