#include "subarrays_above_average.h"

int num_of_subarrays(const int *arr, int n, int k, int threshold) {
    int count = 0;
    for (int i = 0; i + k <= n; i++) {
        int sum = 0;
        for (int j = i; j < i + k; j++) sum += arr[j];
        count += sum >= k * threshold;
    }
    return count;
}
