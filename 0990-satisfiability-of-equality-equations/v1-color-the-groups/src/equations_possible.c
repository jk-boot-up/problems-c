#include "equations_possible.h"

#include <stdbool.h>

#include "vec.h"

static void paint(const Vec *near, int *color, int node, int c) {
    if (color[node] != 0) return;
    color[node] = c;
    for (int i = 0; i < near[node].len; i++) paint(near, color, near[node].data[i], c);
}

bool equations_possible(char *const *equations, int n) {
    Vec near[26] = {{0}};
    int color[26] = {0};
    bool possible = true;
    for (int i = 0; i < n; i++) {
        int a = equations[i][0] - 'a', b = equations[i][3] - 'a';
        if (equations[i][1] == '!') continue;
        vec_push(&near[a], b);
        vec_push(&near[b], a);
    }
    for (int i = 0; i < 26; i++) paint(near, color, i, i + 1);
    for (int i = 0; i < n; i++) {
        if (equations[i][1] == '!' && color[equations[i][0] - 'a'] == color[equations[i][3] - 'a']) possible = false;
    }
    for (int i = 0; i < 26; i++) vec_free(&near[i]);
    return possible;
}
