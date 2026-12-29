//// h
/*
 * Returns the value of a valid expression: a number, a variable, "(add e1 e2)", "(mult e1 e2)" or "(let v1 e1 v2 e2 ... e)".
 */
int evaluate(const char *expression);
//// v1
typedef struct Scope Scope;
struct Scope {
    StrMap values;
    const Scope *outer;
};

static int look_up(const Scope *scope, const char *name) {
    while (!smap_has(&scope->values, name)) scope = scope->outer;
    return (int)smap_get(&scope->values, name, 0);
}

/* Splits an expression at the spaces outside of inner parentheses and leaves its own parentheses out. */
static StrVec split(const char *e) {
    StrVec parts = {0};
    int depth = 0;
    const char *from = e + 1;
    for (const char *c = from; depth >= 0; c++) {
        if (*c == '(') depth++;
        if (*c == ')') depth--;
        if (depth >= 0 && (*c != ' ' || depth > 0)) continue;
        strvec_push(&parts, copy_mem(from, (int)(c - from)));
        from = c + 1;
    }
    return parts;
}

static int value_of(const char *e, const Scope *scope) {
    if (*e != '(') return isalpha((unsigned char)*e) ? look_up(scope, e) : atoi(e);
    StrVec parts = split(e);
    int result;
    if (strcmp(parts.data[0], "let") != 0) {
        int a = value_of(parts.data[1], scope), b = value_of(parts.data[2], scope);
        result = strcmp(parts.data[0], "add") == 0 ? a + b : a * b;
    } else {
        Scope inner = {.outer = scope};
        for (int i = 1; i + 1 < parts.len; i += 2) {
            int value = value_of(parts.data[i + 1], &inner);
            smap_put(&inner.values, parts.data[i], value);
        }
        result = value_of(parts.data[parts.len - 1], &inner);
        smap_free(&inner.values);
    }
    strvec_free(&parts);
    return result;
}

int evaluate(const char *expression) { return value_of(expression, NULL); }
//// v2
typedef struct {
    const char *at; /* the cursor */
    StrMap index;   /* variable -> index in values */
    Vec2 values;    /* a stack for each variable */
} Reader;

static int read_value(Reader *r);

/* Reads up to the next space or ')'. The caller frees the result. */
static char *token(Reader *r) {
    size_t length = strcspn(r->at, " )");
    char *text = copy_mem(r->at, (int)length);
    r->at += length;
    return text;
}

/* Reads a variable and returns the index of its stack, which is created if necessary. */
static int variable(Reader *r) {
    char *name = token(r);
    if (!smap_has(&r->index, name)) {
        smap_put(&r->index, name, r->values.len);
        vec2_push(&r->values, (Vec){0});
    }
    int index = (int)smap_get(&r->index, name, 0);
    free(name);
    return index;
}

static int let(Reader *r) {
    Vec assigned = {0};
    int result;
    while (true) {
        r->at++; /* the space */
        if (!isalpha((unsigned char)*r->at)) {
            result = read_value(r);
            break;
        }
        int v = variable(r);
        if (*r->at == ')') {
            result = vec_top(&r->values.data[v]);
            break;
        }
        r->at++;
        int value = read_value(r);
        vec_push(&r->values.data[v], value);
        vec_push(&assigned, v);
    }
    for (int i = 0; i < assigned.len; i++) vec_pop(&r->values.data[assigned.data[i]]);
    vec_free(&assigned);
    return result;
}

static int read_value(Reader *r) {
    if (isalpha((unsigned char)*r->at)) {
        int v = variable(r);
        return vec_top(&r->values.data[v]);
    }
    if (*r->at != '(') return (int)strtol(r->at, (char **)&r->at, 10);
    r->at++;
    char *operation = token(r);
    int result;
    if (strcmp(operation, "let") == 0) {
        result = let(r);
    } else {
        r->at++;
        int a = read_value(r);
        r->at++;
        int b = read_value(r);
        result = strcmp(operation, "add") == 0 ? a + b : a * b;
    }
    r->at++; /* the closing parenthesis */
    free(operation);
    return result;
}

int evaluate(const char *expression) {
    Reader reader = {.at = expression};
    int result = read_value(&reader);
    smap_free(&reader.index);
    vec2_free(&reader.values);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(14, evaluate("(let x 2 (mult x (let x 3 y 4 (add x y))))"));
    CHECK_INT(2, evaluate("(let x 3 x 2 x)"));
    CHECK_INT(5, evaluate("(let x 1 y 2 x (add x y) (add x y))"));
    CHECK_INT(6, evaluate("(let x 2 (add (let x 3 (let x 4 x)) x))"));
    CHECK_INT(4, evaluate("(let a1 3 b2 (add a1 1) b2)"));
    CHECK_INT(-12, evaluate("(mult 3 -4)"));
}
