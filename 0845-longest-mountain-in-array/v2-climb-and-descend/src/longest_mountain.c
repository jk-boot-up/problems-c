#include "longest_mountain.h"

#include "util.h"

int longest_mountain(const int *arr, int n) {
    int best = 0, foot = 0;
    while (foot + 1 < n) {
        int peak = foot;
        while (peak + 1 < n && arr[peak] < arr[peak + 1]) peak++;
        int end = peak;
        while (end + 1 < n && arr[end] > arr[end + 1]) end++;
        if (peak > foot && end > peak) best = imax(best, end - foot + 1);
        foot = imax(end, foot + 1);
    }
    return best;
}
