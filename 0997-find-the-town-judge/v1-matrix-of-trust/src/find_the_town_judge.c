#include "find_the_town_judge.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int find_judge(int n, int (*trust)[2], int count) {
    bool (*trusts)[n + 1] = xcalloc((size_t)n + 1, sizeof *trusts);
    for (int i = 0; i < count; i++) trusts[trust[i][0]][trust[i][1]] = true;
    int result = -1;
    for (int judge = 1; judge <= n && result < 0; judge++) {
        bool fits = true;
        for (int other = 1; other <= n; other++) {
            if (other != judge && (trusts[judge][other] || !trusts[other][judge])) fits = false;
        }
        if (fits) result = judge;
    }
    free(trusts);
    return result;
}
