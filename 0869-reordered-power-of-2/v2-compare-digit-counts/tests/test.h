/* A tiny test framework: TEST(name) { CHECK_...; } defines a test, RUN(name) runs it. */
#ifndef TEST_H
#define TEST_H

#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long mem_live; /* live heap blocks, counted by mem_check.h */
static int test_failures, test_errors;

#define TEST(name) static void test_##name(void)

#define RUN(name) do { \
    test_errors = 0; \
    long live = mem_live; \
    test_##name(); \
    if (mem_live != live) { printf("    %ld heap block(s) leaked\n", mem_live - live); test_errors++; } \
    printf("%s %s\n", test_errors ? "FAIL" : "PASS", #name); \
    test_failures += test_errors > 0; \
} while (0)

#define TEST_FAIL(...) (printf("    %s:%d: ", __FILE__, __LINE__), printf(__VA_ARGS__), printf("\n"), test_errors++)

/* INTS(1, 2, 3) expands to a pointer and a length, for functions that take (const int *a, int n). */
#define COUNT(type, ...) ((int)(sizeof((type[]){__VA_ARGS__}) / sizeof(type)))
#define INTS(...) (int[]){__VA_ARGS__}, COUNT(int, __VA_ARGS__)
#define STRS(...) (char *[]){__VA_ARGS__}, COUNT(char *, __VA_ARGS__)

/*
 * Grids are passed as (int m, int n, int grid[m][n]): GRID(3, {1, 2, 3}, {4, 5, 6}) expands to 2, 3 and the rows.
 * CGRID(3, "abc", "def") does the same for characters, in rows of n + 1 bytes. ROWS(2, {1, 3}, {2, 6}) expands to
 * the rows and their number, for functions that take (int (*rows)[2], int n).
 */
#define ROWS(k, ...) (int[][k]){__VA_ARGS__}, (int)(sizeof((int[][k]){__VA_ARGS__}) / sizeof(int[k]))
#define GRID(k, ...) (int)(sizeof((int[][k]){__VA_ARGS__}) / sizeof(int[k])), k, (int[][k]){__VA_ARGS__}
#define CGRID(k, ...) (int)(sizeof((char[][(k) + 1]){__VA_ARGS__}) / ((k) + 1)), k, (char[][(k) + 1]){__VA_ARGS__}

#define CHECK(cond) do { if (!(cond)) TEST_FAIL("expected %s", #cond); } while (0)

#define CHECK_INT(expected, actual) do { \
    long long e_ = (expected), a_ = (actual); \
    if (e_ != a_) TEST_FAIL("%s: expected %lld, got %lld", #actual, e_, a_); \
} while (0)

#define CHECK_NEAR(expected, actual) do { \
    double e_ = (expected), a_ = (actual); \
    if (!(fabs(e_ - a_) <= 1e-5)) TEST_FAIL("%s: expected %f, got %f", #actual, e_, a_); \
} while (0)

#define CHECK_STR(expected, actual) do { \
    const char *e_ = (expected), *a_ = (actual); \
    if (!a_ || strcmp(e_, a_) != 0) TEST_FAIL("%s: expected \"%s\", got \"%s\"", #actual, e_, a_ ? a_ : "(null)"); \
} while (0)

/* The same for a string the test must free. */
#define CHECK_STR_FREE(expected, actual) do { \
    char *s_ = (actual); \
    CHECK_STR(expected, s_); \
    free(s_); \
} while (0)

static inline void test_print_ints(const char *label, const int *a, int n) {
    printf(" %s [", label);
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

#define CHECK_ARR(actual, actual_n, ...) do { \
    const int e_[] = {__VA_ARGS__}, *a_ = (actual); \
    int en_ = (int)(sizeof e_ / sizeof *e_), an_ = (actual_n); \
    if (en_ != an_ || memcmp(e_, a_, sizeof e_) != 0) { \
        TEST_FAIL("%s:", #actual); \
        test_print_ints("     expected", e_, en_); \
        test_print_ints("got", a_, an_); \
        printf("\n"); \
    } \
} while (0)

/* Compares a whole two-dimensional int array, row after row. */
#define CHECK_GRID(actual, ...) CHECK_ARR(&(actual)[0][0], (int)(sizeof(actual) / sizeof(int)), __VA_ARGS__)

/*
 * Checks for the containers in vec.h, list_node.h and tree_node.h (include those before this file). They compare with
 * LeetCode notation such as "[[1,2],[3]]" or "[1,null,2]", and free the result. The _ANY checks ignore the order of
 * the rows or strings.
 */
static char test_text[1 << 16];
static int test_len;

#define TEST_PUT(...) (test_len += snprintf(test_text + test_len, sizeof test_text - (size_t)test_len, __VA_ARGS__))

static inline void test_put_ints(const int *a, int n, int null) {
    TEST_PUT("[");
    for (int i = 0; i < n; i++) {
        if (i) TEST_PUT(",");
        if (null && a[i] == INT_MIN) TEST_PUT("null"); else TEST_PUT("%d", a[i]);
    }
    TEST_PUT("]");
}

#define TEST_COMPARE(expected, actual) do { \
    if (strcmp(expected, test_text) != 0) TEST_FAIL("%s: expected %s, got %s", actual, expected, test_text); \
} while (0)

#ifdef VEC_H
static inline int test_cmp_row(const void *a, const void *b) {
    const Vec *x = a, *y = b;
    for (int i = 0; i < x->len && i < y->len; i++) {
        if (x->data[i] != y->data[i]) return x->data[i] < y->data[i] ? -1 : 1;
    }
    return (x->len > y->len) - (x->len < y->len);
}

static inline int test_cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static inline void test_put_vec2(Vec2 v, int sort) {
    if (sort && v.len) qsort(v.data, (size_t)v.len, sizeof *v.data, test_cmp_row);
    TEST_PUT("[");
    for (int i = 0; i < v.len; i++) {
        if (i) TEST_PUT(",");
        test_put_ints(v.data[i].data, v.data[i].len, 0);
    }
    TEST_PUT("]");
}

static inline void test_put_strs(StrVec v, int sort) {
    if (sort && v.len) qsort(v.data, (size_t)v.len, sizeof *v.data, test_cmp_str);
    TEST_PUT("[");
    for (int i = 0; i < v.len; i++) TEST_PUT(i ? ",%s" : "%s", v.data[i]);
    TEST_PUT("]");
}

#define CHECK_VEC(expected, actual) do { \
    Vec v_ = (actual); test_len = 0; test_put_ints(v_.data, v_.len, 0); TEST_COMPARE(expected, #actual); vec_free(&v_); \
} while (0)
#define CHECK_VEC2_(expected, actual, sort) do { \
    Vec2 v_ = (actual); test_len = 0; test_put_vec2(v_, sort); TEST_COMPARE(expected, #actual); vec2_free(&v_); \
} while (0)
#define CHECK_VEC2(expected, actual) CHECK_VEC2_(expected, actual, 0)
#define CHECK_VEC2_ANY(expected, actual) CHECK_VEC2_(expected, actual, 1)
#define CHECK_STRVEC_(expected, actual, sort) do { \
    StrVec v_ = (actual); test_len = 0; test_put_strs(v_, sort); TEST_COMPARE(expected, #actual); strvec_free(&v_); \
} while (0)
#define CHECK_STRVEC(expected, actual) CHECK_STRVEC_(expected, actual, 0)
#define CHECK_STRVEC_ANY(expected, actual) CHECK_STRVEC_(expected, actual, 1)
#endif

#ifdef LIST_NODE_H
#define CHECK_LIST(expected, actual) do { \
    ListNode *h_ = (actual); \
    test_len = 0; \
    TEST_PUT("["); \
    for (ListNode *n_ = h_; n_; n_ = n_->next) TEST_PUT(n_ == h_ ? "%d" : ",%d", n_->val); \
    TEST_PUT("]"); \
    TEST_COMPARE(expected, #actual); \
    list_free(h_); \
} while (0)
#endif

#ifdef TREE_NODE_H
#define CHECK_TREE(expected, actual) do { \
    TreeNode *t_ = (actual); \
    int n_, *a_ = tree_to_array(t_, &n_); \
    test_len = 0; \
    test_put_ints(a_, n_, 1); \
    TEST_COMPARE(expected, #actual); \
    free(a_); \
    tree_free(t_); \
} while (0)
#endif

#endif
