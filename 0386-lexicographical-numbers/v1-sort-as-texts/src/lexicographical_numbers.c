#include "lexicographical_numbers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef char Text[12];

static int by_text(const void *a, const void *b) { return strcmp(a, b); }

void lexical_order(int n, int *out) {
    Text *texts = xmalloc((size_t)n * sizeof *texts);
    for (int i = 0; i < n; i++) snprintf(texts[i], sizeof texts[i], "%d", i + 1);
    qsort(texts, (size_t)n, sizeof *texts, by_text);
    for (int i = 0; i < n; i++) out[i] = atoi(texts[i]);
    free(texts);
}
