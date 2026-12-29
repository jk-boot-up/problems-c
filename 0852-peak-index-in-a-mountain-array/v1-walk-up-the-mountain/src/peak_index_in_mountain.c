#include "peak_index_in_mountain.h"

int peak_index_in_mountain_array(const int *arr, int n) {
    int i = 0;
    while (i + 1 < n && arr[i] < arr[i + 1]) i++;
    return i;
}
