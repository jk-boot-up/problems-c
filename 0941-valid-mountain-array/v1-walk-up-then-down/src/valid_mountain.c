#include "valid_mountain.h"

#include <stdbool.h>

bool valid_mountain_array(const int *arr, int n) {
    int i = 0, last = n - 1;
    while (i < last && arr[i] < arr[i + 1]) i++;
    if (i == 0 || i == last) return false;
    while (i < last && arr[i] > arr[i + 1]) i++;
    return i == last;
}
