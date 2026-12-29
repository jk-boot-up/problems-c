#include "sum_odd_length_subarrays.h"

int sum_odd_length_subarrays(const int *arr, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        int parts = (i + 1) * (n - i); /* all parts that contain arr[i] */
        sum += arr[i] * ((parts + 1) / 2);
    }
    return sum;
}
