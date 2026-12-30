/* malloc, calloc and realloc that never return NULL: when memory runs out, they print a message and stop the program. */
#ifndef ALLOC_H
#define ALLOC_H

#include <stdio.h>
#include <stdlib.h>

static inline void *alloc_check(void *p, size_t size) {
    if (!p && size > 0) {
        fprintf(stderr, "out of memory\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

static inline void *xmalloc(size_t size) { return alloc_check(malloc(size), size); }

/* The memory starts out as zeros. */
static inline void *xcalloc(size_t count, size_t size) { return alloc_check(calloc(count, size), count && size); }

static inline void *xrealloc(void *old, size_t size) { return alloc_check(realloc(old, size), size); }

#endif
