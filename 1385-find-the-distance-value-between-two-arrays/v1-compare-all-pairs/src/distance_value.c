#include "distance_value.h"

#include <stdlib.h>

int find_the_distance_value(const int *arr1, int m, const int *arr2, int n, int d) {
    int count = 0;
    for (int i = 0; i < m; i++) {
        int j = 0;
        while (j < n && abs(arr1[i] - arr2[j]) > d) j++;
        count += j == n;
    }
    return count;
}
