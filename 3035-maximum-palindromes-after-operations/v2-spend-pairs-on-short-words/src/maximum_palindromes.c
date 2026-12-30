#include "maximum_palindromes.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_palindromes_after_operations(char *const *words, int n) {
    int count[26] = {0}, pairs = 0, made = 0, *need = xmalloc((size_t)n * sizeof *need);
    for (int i = 0; i < n; i++) {
        need[i] = (int)strlen(words[i]) / 2;
        for (const char *c = words[i]; *c; c++) count[*c - 'a']++;
    }
    for (int i = 0; i < 26; i++) pairs += count[i] / 2;
    sort_ints(need, n);
    while (made < n && need[made] <= pairs) pairs -= need[made++];
    free(need);
    return made;
}
