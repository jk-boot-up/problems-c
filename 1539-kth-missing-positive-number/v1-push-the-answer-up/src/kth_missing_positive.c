#include "kth_missing_positive.h"

int find_kth_positive(const int *arr, int n, int k) {
    for (int i = 0; i < n && arr[i] <= k; i++) k++; /* one more number is not missing */
    return k;
}
