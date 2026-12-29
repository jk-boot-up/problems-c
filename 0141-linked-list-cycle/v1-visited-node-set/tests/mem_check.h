/*
 * Included in front of every file of the test build (cc -include). It counts live heap blocks, so that a test
 * whose code forgets to free something fails, also on systems where the sanitizer has no leak detector.
 */
#ifndef MEM_CHECK_H
#define MEM_CHECK_H

#include <stdlib.h>
#include <string.h>

/* GCC cannot know that an int length is never negative, and warns about huge sizes after inlining. */
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Walloc-size-larger-than="
#endif

extern long mem_live;

static inline void *mem_malloc(size_t n) {
    void *p = malloc(n);
    if (!p) abort();
    mem_live++;
    return p;
}

static inline void *mem_calloc(size_t n, size_t size) {
    void *p = calloc(n, size);
    if (!p && n && size) abort();
    mem_live += p != NULL;
    return p;
}

static inline void *mem_realloc(void *old, size_t n) {
    int fresh = old == NULL;
    void *p = realloc(old, n);
    if (!p) abort();
    mem_live += fresh;
    return p;
}

static inline void mem_free(void *p) {
    mem_live -= p != NULL;
    free(p);
}

#define malloc(n) mem_malloc(n)
#define calloc(n, size) mem_calloc(n, size)
#define realloc(p, n) mem_realloc(p, n)
#define free(p) mem_free(p)

#endif
