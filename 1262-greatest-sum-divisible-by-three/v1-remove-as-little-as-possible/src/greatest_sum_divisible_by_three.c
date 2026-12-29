#include "greatest_sum_divisible_by_three.h"

#include "util.h"

int max_sum_div_three(const int *nums, int n) {
    const int none = 100000;
    int small[3][2] = {{none, none}, {none, none}, {none, none}}, sum = 0; /* the two smallest per remainder */
    for (int i = 0; i < n; i++) {
        int *s = small[nums[i] % 3];
        sum += nums[i];
        if (nums[i] < s[0]) {
            s[1] = s[0];
            s[0] = nums[i];
        } else if (nums[i] < s[1]) {
            s[1] = nums[i];
        }
    }
    int r = sum % 3;
    if (r == 0) return sum;
    return imax(0, sum - imin(small[r][0], small[3 - r][0] + small[3 - r][1]));
}
