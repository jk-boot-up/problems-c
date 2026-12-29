#include "relative_sort_array.h"

void relative_sort_array(int *arr1, int n, const int *arr2, int k) {
    int count[1001] = {0}, at = 0;
    for (int i = 0; i < n; i++) count[arr1[i]]++;
    for (int i = 0; i < k; i++) {
        for (; count[arr2[i]] > 0; count[arr2[i]]--) arr1[at++] = arr2[i];
    }
    for (int x = 0; x <= 1000; x++) {
        for (; count[x] > 0; count[x]--) arr1[at++] = x;
    }
}
