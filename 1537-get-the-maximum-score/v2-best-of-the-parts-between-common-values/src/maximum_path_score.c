#include "maximum_path_score.h"

#include "util.h"

int max_sum(const int *nums1, int m, const int *nums2, int n) {
    long long a = 0, b = 0; /* best sums of the paths that end in each array */
    int i = 0, j = 0;
    while (i < m || j < n) {
        if (j == n || (i < m && nums1[i] < nums2[j])) {
            a += nums1[i++];
        } else if (i == m || nums2[j] < nums1[i]) {
            b += nums2[j++];
        } else {
            a = b = lmax(a, b) + nums1[i++];
            j++;
        }
    }
    return (int)(lmax(a, b) % 1000000007);
}
