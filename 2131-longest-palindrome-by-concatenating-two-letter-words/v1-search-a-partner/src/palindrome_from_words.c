#include "palindrome_from_words.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int longest_palindrome(char *const *words, int n) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int length = 0, middle = 0;
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        const char *w = words[i];
        for (int j = i + 1; j < n && !used[i]; j++) {
            if (used[j] || w[0] != words[j][1] || w[1] != words[j][0]) continue;
            used[i] = used[j] = true;
            length += 4;
        }
        if (!used[i] && w[0] == w[1]) middle = 2;
    }
    free(used);
    return length + middle;
}
