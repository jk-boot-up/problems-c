#include "words_in_words.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    int next[26]; /* indices of the children, 0 if there is none */
    int visits;
} Node;

StrVec string_matching(char *const *words, int n) {
    size_t most = 1; /* the root and at most one node per letter of each suffix */
    for (int i = 0; i < n; i++) most += strlen(words[i]) * (strlen(words[i]) + 1) / 2;
    Node *nodes = xcalloc(most, sizeof *nodes);
    int size = 1;
    for (int i = 0; i < n; i++) {
        for (const char *suffix = words[i]; *suffix; suffix++) {
            int node = 0;
            for (const char *c = suffix; *c; c++) {
                int *next = &nodes[node].next[*c - 'a'];
                if (*next == 0) *next = size++;
                node = *next;
                nodes[node].visits++;
            }
        }
    }
    StrVec out = {0};
    for (int i = 0; i < n; i++) {
        int node = 0;
        for (const char *c = words[i]; *c; c++) node = nodes[node].next[*c - 'a'];
        if (nodes[node].visits > 1) strvec_push(&out, copy_str(words[i]));
    }
    free(nodes);
    return out;
}
