#include "maximum_palindromes.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_palindromes_after_operations(char *const *words, int n) {
    int count[26] = {0}, pairs = 0;
    for (int i = 0; i < n; i++) {
        for (const char *c = words[i]; *c; c++) count[*c - 'a']++;
    }
    for (int i = 0; i < 26; i++) pairs += count[i] / 2;
    int *most = xcalloc((size_t)pairs + 1, sizeof *most); /* most[p]: palindromes with p pairs of equal letters */
    for (int i = 0; i < n; i++) {
        int need = (int)strlen(words[i]) / 2;
        for (int p = pairs; p >= need; p--) most[p] = imax(most[p], most[p - need] + 1);
    }
    int result = most[pairs];
    free(most);
    return result;
}
