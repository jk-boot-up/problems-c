#include "rotate_function.h"

#include "util.h"

int max_rotate_function(const int *nums, int n) {
    int sum = 0, f = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        f += i * nums[i];
    }
    int best = f;
    for (int k = 1; k < n; k++) { /* all move up by one, the last one goes to the front */
        f += sum - n * nums[n - k];
        best = imax(best, f);
    }
    return best;
}
