#include "palindrome_moves.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

int min_moves_to_make_palindrome(const char *s) {
    int n = (int)strlen(s), place = 0, moves = 0, first[26] = {0};
    Vec at[26] = {{0}}; /* indices of each letter; the ones from first on have no target yet */
    for (int i = 0; i < n; i++) vec_push(&at[s[i] - 'a'], i);
    int *target = xmalloc((size_t)n * sizeof *target), *tree = xcalloc((size_t)n + 1, sizeof *tree);
    for (int i = 0; i < n; i++) target[i] = -1;
    for (int i = 0; i < n; i++) {
        if (target[i] >= 0) continue;
        int c = s[i] - 'a';
        if (++first[c] == at[c].len) {
            target[i] = n / 2;
        } else {
            target[i] = place;
            target[vec_pop(&at[c])] = n - 1 - place++;
        }
    }
    for (int i = 0; i < n; i++) {
        moves += i; /* all earlier ones, minus those with a smaller target */
        for (int k = target[i] + 1; k > 0; k &= k - 1) moves -= tree[k];
        for (int k = target[i] + 1; k <= n; k += k & -k) tree[k]++;
    }
    for (int c = 0; c < 26; c++) vec_free(&at[c]);
    free(target);
    free(tree);
    return moves;
}
