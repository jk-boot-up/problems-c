#include "wiggle_sort_two.h"

void wiggle_sort(int *nums, int n) {
    int count[5001] = {0}, value = 5000;
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int start = 1; start >= 0; start--) { /* first the odd places, then the even ones */
        for (int i = start; i < n; i += 2) {
            while (count[value] == 0) value--;
            nums[i] = value;
            count[value]--;
        }
    }
}
