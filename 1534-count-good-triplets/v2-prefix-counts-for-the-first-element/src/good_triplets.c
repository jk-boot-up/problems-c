#include "good_triplets.h"

#include <stdlib.h>

#include "util.h"

int count_good_triplets(const int *arr, int n, int a, int b, int c) {
    enum { MAX = 1000 };
    int up_to[MAX + 2] = {0}, total = 0; /* up_to[v + 1]: earlier numbers of at most v */
    for (int j = 0; j < n; j++) {
        for (int k = j + 1; k < n; k++) {
            if (abs(arr[j] - arr[k]) > b) continue;
            int low = imax(0, imax(arr[j] - a, arr[k] - c)), high = imin(MAX, imin(arr[j] + a, arr[k] + c));
            if (low <= high) total += up_to[high + 1] - up_to[low];
        }
        for (int v = arr[j]; v <= MAX; v++) up_to[v + 1]++;
    }
    return total;
}
