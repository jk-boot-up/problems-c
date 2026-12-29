#include "subarrays_above_average.h"

int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int sum = -k * threshold, count = 0; /* sum of the window minus the needed sum */
    for (int i = 0; i < n; i++) {
        sum += arr[i];
        if (i >= k) sum -= arr[i - k];
        count += i >= k - 1 && sum >= 0;
    }
    return count;
}
