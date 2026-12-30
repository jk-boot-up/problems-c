#include "bulls_and_cows.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *get_hint(const char *secret, const char *guess) {
    int n = (int)strlen(secret), bulls = 0, cows = 0;
    bool *used = xcalloc((size_t)n, sizeof *used);
    for (int i = 0; i < n; i++) {
        used[i] = secret[i] == guess[i];
        bulls += used[i];
    }
    for (int i = 0; i < n; i++) {
        if (secret[i] == guess[i]) continue;
        int j = 0;
        while (j < n && (used[j] || secret[j] != guess[i])) j++;
        if (j == n) continue;
        used[j] = true;
        cows++;
    }
    free(used);
    char hint[32];
    snprintf(hint, sizeof hint, "%dA%dB", bulls, cows);
    return copy_str(hint);
}
