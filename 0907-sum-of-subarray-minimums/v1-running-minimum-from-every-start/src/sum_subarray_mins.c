#include "sum_subarray_mins.h"

#include "util.h"

int sum_subarray_mins(const int *arr, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int min = arr[i];
        for (int j = i; j < n; j++) {
            min = imin(min, arr[j]);
            sum += min;
        }
    }
    return (int)(sum % 1000000007);
}
