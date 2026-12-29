#include "lisp_expression.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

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
