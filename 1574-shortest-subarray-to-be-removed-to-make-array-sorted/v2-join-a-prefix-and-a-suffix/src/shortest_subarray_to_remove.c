#include "shortest_subarray_to_remove.h"

#include "util.h"

int find_length_of_shortest_subarray(const int *arr, int n) {
    int right = n - 1;
    while (right > 0 && arr[right - 1] <= arr[right]) right--;
    int best = right;
    for (int left = 0; left < right && (left == 0 || arr[left - 1] <= arr[left]); left++) {
        while (right < n && arr[right] < arr[left]) right++;
        best = imin(best, right - left - 1);
    }
    return best;
}
