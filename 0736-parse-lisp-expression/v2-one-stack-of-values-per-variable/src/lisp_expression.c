#include "lisp_expression.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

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
