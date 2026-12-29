#include "equations_possible.h"

#include <stdbool.h>

static int find(int *parent, int x) { return parent[x] == x ? x : (parent[x] = find(parent, parent[x])); }

bool equations_possible(char *const *equations, int n) {
    int parent[26];
    for (int i = 0; i < 26; i++) parent[i] = i;
    for (int i = 0; i < n; i++) {
        const char *e = equations[i];
        if (e[1] == '=') parent[find(parent, e[0] - 'a')] = find(parent, e[3] - 'a');
    }
    for (int i = 0; i < n; i++) {
        const char *e = equations[i];
        if (e[1] == '!' && find(parent, e[0] - 'a') == find(parent, e[3] - 'a')) return false;
    }
    return true;
}
