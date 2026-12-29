#include "longest_harmonious_subsequence.h"

#include "util.h"

int find_lhs(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int same = 0, larger = 0;
        for (int j = 0; j < n; j++) {
            if (nums[j] == nums[i]) same++;
            else if ((long long)nums[j] - 1 == nums[i]) larger++;
        }
        if (larger > 0) best = imax(best, same + larger);
    }
    return best;
}
