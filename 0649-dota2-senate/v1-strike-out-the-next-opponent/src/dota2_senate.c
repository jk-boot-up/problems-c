#include "dota2_senate.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

const char *predict_party_victory(const char *senate) {
    int n = (int)strlen(senate), i = 0;
    bool *banned = xcalloc((size_t)n, sizeof *banned);
    while (true) {
        if (!banned[i]) {
            int j = (i + 1) % n;
            while (j != i && (banned[j] || senate[j] == senate[i])) j = (j + 1) % n;
            if (j == i) break; /* no opponent is left */
            banned[j] = true;
        }
        i = (i + 1) % n;
    }
    free(banned);
    return senate[i] == 'R' ? "Radiant" : "Dire";
}
