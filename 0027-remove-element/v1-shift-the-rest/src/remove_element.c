#include "remove_element.h"

int remove_element(int *nums, int n, int val) {
    int size = n, i = 0;
    while (i < size) {
        if (nums[i] != val) {
            i++;
            continue;
        }
        for (int j = i + 1; j < size; j++) nums[j - 1] = nums[j];
        size--;
    }
    return size;
}
