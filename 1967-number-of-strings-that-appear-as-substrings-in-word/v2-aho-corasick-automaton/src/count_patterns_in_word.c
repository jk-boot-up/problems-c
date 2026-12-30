#include "count_patterns_in_word.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int num_of_strings(char *const *patterns, int n, const char *word) {
    size_t room = 1;
    for (int p = 0; p < n; p++) room += strlen(patterns[p]);
    int (*next)[26] = xcalloc(room, sizeof *next), size = 1; /* the trie; node 0 is the root, 0 means no child */
    int *end = xmalloc((size_t)n * sizeof *end);             /* the node of each pattern */
    for (int p = 0; p < n; p++) {
        int node = 0;
        for (const char *c = patterns[p]; *c; c++) {
            int *child = &next[node][*c - 'a'];
            if (*child == 0) *child = size++;
            node = *child;
        }
        end[p] = node;
    }
    int *fail = xcalloc(room, sizeof *fail), *order = xcalloc(room, sizeof *order), found = 1; /* order: root first, by depth */
    for (int i = 0; i < found; i++) {
        int node = order[i];
        for (int c = 0; c < 26; c++) {
            int child = next[node][c], shortcut = node == 0 ? 0 : next[fail[node]][c];
            if (child == 0) {
                next[node][c] = shortcut;
            } else {
                fail[child] = shortcut;
                order[found++] = child;
            }
        }
    }
    bool *reached = xcalloc(room, sizeof *reached);
    for (int state = 0; *word; word++) {
        state = next[state][*word - 'a'];
        reached[state] = true;
    }
    for (int i = found - 1; i > 0; i--) {
        if (reached[order[i]]) reached[fail[order[i]]] = true;
    }
    int count = 0;
    for (int p = 0; p < n; p++) count += reached[end[p]];
    free(next);
    free(end);
    free(fail);
    free(order);
    free(reached);
    return count;
}
