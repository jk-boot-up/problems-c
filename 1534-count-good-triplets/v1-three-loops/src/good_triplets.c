#include "good_triplets.h"

#include <stdlib.h>

int count_good_triplets(const int *arr, int n, int a, int b, int c) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (abs(arr[i] - arr[j]) > a) continue;
            for (int k = j + 1; k < n; k++) total += abs(arr[j] - arr[k]) <= b && abs(arr[i] - arr[k]) <= c;
        }
    }
    return total;
}
