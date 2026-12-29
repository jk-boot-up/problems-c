#include "alternating_groups.h"

int number_of_alternating_groups(const int *colors, int n, int k) {
    int run = 1, groups = 0;
    for (int i = 1; i < n + k - 1; i++) {
        run = colors[i % n] != colors[(i - 1) % n] ? run + 1 : 1;
        groups += run >= k; /* a group ends here */
    }
    return groups;
}
