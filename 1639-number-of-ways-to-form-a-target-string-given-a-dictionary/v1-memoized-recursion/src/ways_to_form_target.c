#include "ways_to_form_target.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    const char *target;
    int size, columns;
    int (*letters)[26]; /* letters[c][x]: words with letter x in column c */
    long long *memo;    /* for each letter of target and each column; -1 = not known yet */
} State;

/* Ways to form the target from letter j on with the columns from column on. */
static long long ways(State *s, int j, int column) {
    if (j == s->size) return 1;
    if (s->columns - column < s->size - j) return 0;
    long long *known = &s->memo[j * s->columns + column];
    if (*known >= 0) return *known;
    long long use = s->letters[column][s->target[j] - 'a'], sum = ways(s, j, column + 1);
    if (use > 0) sum += use * ways(s, j + 1, column + 1);
    return *known = sum % 1000000007;
}

int num_ways(char *const *words, int count, const char *target) {
    State s = {.target = target, .size = (int)strlen(target), .columns = (int)strlen(words[0])};
    int cells = s.size * s.columns;
    s.letters = xcalloc((size_t)s.columns, sizeof *s.letters);
    s.memo = xmalloc((size_t)cells * sizeof *s.memo);
    for (int i = 0; i < cells; i++) s.memo[i] = -1;
    for (int w = 0; w < count; w++) {
        for (int c = 0; c < s.columns; c++) s.letters[c][words[w][c] - 'a']++;
    }
    int result = (int)ways(&s, 0, 0);
    free(s.letters);
    free(s.memo);
    return result;
}
