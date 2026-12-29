#include "alternating_groups.h"

int number_of_alternating_groups(const int *colors, int n, int k) {
    int groups = 0;
    for (int i = 0; i < n; i++) {
        int length = 1;
        while (length < k && colors[(i + length) % n] != colors[(i + length - 1) % n]) length++;
        groups += length == k;
    }
    return groups;
}
