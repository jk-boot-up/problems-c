#include "number_of_lis.h"

typedef struct {
    int longest, count;
} Best;

/* nums[last] is the last number of a subsequence with this length. */
static void extend(const int *nums, int n, int last, int length, Best *best) {
    if (length > best->longest) *best = (Best){length, 0};
    if (length == best->longest) best->count++;
    for (int i = last + 1; i < n; i++) {
        if (nums[i] > nums[last]) extend(nums, n, i, length + 1, best);
    }
}

int find_number_of_lis(const int *nums, int n) {
    Best best = {0, 0};
    for (int i = 0; i < n; i++) extend(nums, n, i, 1, &best);
    return best.count;
}
