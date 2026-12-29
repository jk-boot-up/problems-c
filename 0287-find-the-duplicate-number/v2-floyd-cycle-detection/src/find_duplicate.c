#include "find_duplicate.h"

int find_duplicate(const int *nums, int n) {
    (void)n; /* the values themselves keep us inside the array */
    int slow = nums[0], fast = nums[nums[0]];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    slow = 0;
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;
}
