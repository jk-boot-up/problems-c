#include "concatenation_of_array.h"

void get_concatenation(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) out[i] = out[i + n] = nums[i];
}
