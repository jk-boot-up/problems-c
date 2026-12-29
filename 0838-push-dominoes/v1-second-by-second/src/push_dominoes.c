#include "push_dominoes.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

char *push_dominoes(const char *dominoes) {
    char *now = copy_str(dominoes), *next = copy_str(dominoes);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; now[i]; i++) {
            if (now[i] != '.') continue;
            bool from_left = i > 0 && now[i - 1] == 'R', from_right = now[i + 1] == 'L';
            if (from_left == from_right) continue;
            next[i] = from_left ? 'R' : 'L';
            changed = true;
        }
        strcpy(now, next);
    }
    free(next);
    return now;
}
