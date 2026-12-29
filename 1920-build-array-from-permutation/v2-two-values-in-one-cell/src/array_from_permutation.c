#include "array_from_permutation.h"

void build_array(int *nums, int n) {
    for (int i = 0; i < n; i++) nums[i] += n * (nums[nums[i]] % n);
    for (int i = 0; i < n; i++) nums[i] /= n;
}
