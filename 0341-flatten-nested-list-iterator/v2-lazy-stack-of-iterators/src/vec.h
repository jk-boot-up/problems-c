/* Growable arrays written from scratch: Vec holds ints, Vec2 holds rows of ints, StrBuf builds a string. */
#ifndef VEC_H
#define VEC_H

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Start with Vec v = {0}; free with vec_free or hand v.data to the caller. */
typedef struct {
    int *data;
    int len;
    int cap;
} Vec;

static inline void vec_push(Vec *v, int x) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8; /* doubling makes a push O(1) on average */
        v->data = xrealloc(v->data, (size_t)v->cap * sizeof *v->data);
    }
    v->data[v->len++] = x;
}

static inline int vec_pop(Vec *v) { return v->data[--v->len]; }

static inline int vec_top(const Vec *v) { return v->data[v->len - 1]; }

static inline void vec_free(Vec *v) {
    free(v->data);
    *v = (Vec){0};
}

static inline Vec vec_copy(const int *data, int n) {
    Vec v = {0};
    for (int i = 0; i < n; i++) vec_push(&v, data[i]);
    return v;
}

/* A list of rows; each row is a Vec it owns. */
typedef struct {
    Vec *data;
    int len;
    int cap;
} Vec2;

static inline void vec2_push(Vec2 *v, Vec row) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8;
        v->data = xrealloc(v->data, (size_t)v->cap * sizeof *v->data);
    }
    v->data[v->len++] = row;
}

static inline void vec2_free(Vec2 *v) {
    for (int i = 0; i < v->len; i++) vec_free(&v->data[i]);
    free(v->data);
    *v = (Vec2){0};
}

/* A list of strings it owns. */
typedef struct {
    char **data;
    int len;
    int cap;
} StrVec;

/* Appends s itself, which must come from malloc; the list frees it. */
static inline void strvec_push(StrVec *v, char *s) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8;
        v->data = xrealloc(v->data, (size_t)v->cap * sizeof *v->data);
    }
    v->data[v->len++] = s;
}

static inline void strvec_free(StrVec *v) {
    for (int i = 0; i < v->len; i++) free(v->data[i]);
    free(v->data);
    *v = (StrVec){0};
}

/* Start with StrBuf b = {0}; sb_take returns the finished string, which the caller frees. */
typedef struct {
    char *data;
    int len;
    int cap;
} StrBuf;

static inline void sb_reserve(StrBuf *b, int extra) {
    if (b->len + extra + 1 > b->cap) {
        b->cap = (b->len + extra + 1) * 2;
        b->data = xrealloc(b->data, (size_t)b->cap);
    }
}

static inline void sb_char(StrBuf *b, char c) {
    sb_reserve(b, 1);
    b->data[b->len++] = c;
    b->data[b->len] = '\0';
}

static inline void sb_mem(StrBuf *b, const char *s, int n) {
    sb_reserve(b, n);
    if (n > 0) memcpy(b->data + b->len, s, (size_t)n);
    b->len += n;
    b->data[b->len] = '\0';
}

static inline void sb_str(StrBuf *b, const char *s) { sb_mem(b, s, (int)strlen(s)); }

static inline void sb_int(StrBuf *b, long long x) {
    char digits[24];
    int n = 0;
    unsigned long long u = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;
    do digits[n++] = (char)('0' + u % 10); while (u /= 10);
    if (x < 0) digits[n++] = '-';
    while (n > 0) sb_char(b, digits[--n]);
}

static inline char *sb_take(StrBuf *b) {
    sb_reserve(b, 0);
    b->data[b->len] = '\0';
    char *s = b->data;
    *b = (StrBuf){0};
    return s;
}

#endif
