//// h
/* Evaluates an expression in reverse Polish notation; division truncates toward zero. */
int eval_rpn(char *const *tokens, int n);
//// v1
typedef struct {
    char op; /* 0 for a number */
    int number;
} Token;

int eval_rpn(char *const *tokens, int n) {
    Token *list = xmalloc((size_t)n * sizeof *list);
    for (int i = 0; i < n; i++) {
        bool is_op = strchr("+-*/", tokens[i][0]) && tokens[i][1] == '\0';
        list[i] = (Token){is_op ? tokens[i][0] : 0, is_op ? 0 : atoi(tokens[i])};
    }
    int i = 0;
    while (n > 1) {
        while (!list[i].op) i++;
        int a = list[i - 2].number, b = list[i - 1].number, value;
        switch (list[i].op) {
            case '+': value = a + b; break;
            case '-': value = a - b; break;
            case '*': value = a * b; break;
            default: value = a / b;
        }
        list[i - 2] = (Token){0, value}; /* three tokens become one */
        memmove(list + i - 1, list + i + 1, (size_t)(n - i - 1) * sizeof *list);
        n -= 2;
        i--;
    }
    int result = list[0].number;
    free(list);
    return result;
}
//// v2
int eval_rpn(char *const *tokens, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), top = 0;
    for (int i = 0; i < n; i++) {
        const char *t = tokens[i];
        if (t[1] != '\0' || !strchr("+-*/", t[0])) { /* a number */
            stack[top++] = atoi(t);
            continue;
        }
        int b = stack[--top], a = stack[--top];
        switch (t[0]) {
            case '+': stack[top++] = a + b; break;
            case '-': stack[top++] = a - b; break;
            case '*': stack[top++] = a * b; break;
            default: stack[top++] = a / b;
        }
    }
    int result = stack[0];
    free(stack);
    return result;
}
//// test
TEST(simple) {
    CHECK_INT(9, eval_rpn(STRS("2", "1", "+", "3", "*")));
}

TEST(division) {
    CHECK_INT(6, eval_rpn(STRS("4", "13", "5", "/", "+")));
}

TEST(longer) {
    CHECK_INT(22, eval_rpn(STRS("10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+")));
}
