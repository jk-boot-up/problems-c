#include "three_sum_multiplicity.h"

int three_sum_multi(const int *arr, int n, int target) {
    long long pairs[201] = {0}, total = 0; /* earlier pairs by their sum */
    for (int k = 0; k < n; k++) {
        int missing = target - arr[k];
        if (0 <= missing && missing <= 200) total += pairs[missing];
        for (int i = 0; i < k; i++) pairs[arr[i] + arr[k]]++;
    }
    return (int)(total % 1000000007);
}
