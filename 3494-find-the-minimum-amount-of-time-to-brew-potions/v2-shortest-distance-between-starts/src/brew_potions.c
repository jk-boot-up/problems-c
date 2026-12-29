#include "brew_potions.h"

#include "util.h"

long long min_time(const int *skill, int n, const int *mana, int m) {
    long long start = 0, sum = 0;
    for (int i = 0; i < n; i++) sum += skill[i];
    for (int j = 1; j < m; j++) {
        long long before = 0, wait = 0; /* before: sum of the skills of the earlier wizards */
        for (int i = 0; i < n; i++) {
            wait = lmax(wait, (before + skill[i]) * mana[j - 1] - before * mana[j]);
            before += skill[i];
        }
        start += wait;
    }
    return start + sum * mana[m - 1];
}
