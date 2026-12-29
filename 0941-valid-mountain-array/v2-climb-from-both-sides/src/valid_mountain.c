#include "valid_mountain.h"

#include <stdbool.h>

bool valid_mountain_array(const int *arr, int n) {
    int left = 0, right = n - 1;
    while (left + 1 < n && arr[left] < arr[left + 1]) left++;
    while (right > 0 && arr[right - 1] > arr[right]) right--;
    return left == right && left > 0 && right < n - 1;
}
