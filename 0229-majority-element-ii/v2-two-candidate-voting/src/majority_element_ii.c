#include "majority_element_ii.h"

#include "vec.h"

Vec majority_element(const int *nums, int n) {
    int c1 = 0, c2 = 1, n1 = 0, n2 = 0; /* two candidates and their votes */
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (x == c1) {
            n1++;
        } else if (x == c2) {
            n2++;
        } else if (n1 == 0) {
            c1 = x;
            n1 = 1;
        } else if (n2 == 0) {
            c2 = x;
            n2 = 1;
        } else {
            n1--;
            n2--;
        }
    }
    n1 = n2 = 0;
    for (int i = 0; i < n; i++) { /* count them, since a candidate may have too few votes */
        if (nums[i] == c1) n1++;
        else if (nums[i] == c2) n2++;
    }
    Vec out = {0};
    if (n1 > n / 3) vec_push(&out, c1);
    if (n2 > n / 3) vec_push(&out, c2);
    return out;
}
