#include "best_closing_time.h"

int best_closing_time(const char *customers) {
    int score = 0, best = 0, hour = 0;
    for (int i = 0; customers[i]; i++) {
        score += customers[i] == 'Y' ? 1 : -1;
        if (score <= best) continue;
        best = score;
        hour = i + 1;
    }
    return hour;
}
