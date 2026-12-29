#include "frequency_sort.h"

void frequency_sort(const int *nums, int n, int *out) {
    int count[201] = {0};
    for (int i = 0; i < n; i++) count[nums[i] + 100]++;
    for (int k = 0; k < n;) {
        int best = -1;
        for (int v = 0; v < 201; v++) {
            if (count[v] > 0 && (best < 0 || count[v] <= count[best])) best = v;
        }
        for (; count[best] > 0; count[best]--) out[k++] = best - 100;
    }
}
