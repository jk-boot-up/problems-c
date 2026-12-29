#include "best_closing_time.h"

#include <string.h>

int best_closing_time(const char *customers) {
    int n = (int)strlen(customers), best = n + 1, hour = 0;
    for (int j = 0; j <= n; j++) {
        int penalty = 0;
        for (int i = 0; i < n; i++) penalty += customers[i] == (i < j ? 'N' : 'Y');
        if (penalty >= best) continue;
        best = penalty;
        hour = j;
    }
    return hour;
}
