#include "max_frequency_elements.h"

int max_frequency_elements(const int *nums, int n) {
    int count[101] = {0}, most = 0, total = 0;
    for (int i = 0; i < n; i++) {
        int c = ++count[nums[i]];
        if (c > most) most = total = c;
        else if (c == most) total += c;
    }
    return total;
}
