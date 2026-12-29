#include "find_k_closest_elements.h"

#include <stdlib.h>

#include "vec.h"

Vec find_closest_elements(const int *arr, int n, int k, int x) {
    int left = 0, right = n - 1;
    while (right - left >= k) {
        if (abs(arr[left] - x) > abs(arr[right] - x)) left++;
        else right--;
    }
    return vec_copy(arr + left, k);
}
