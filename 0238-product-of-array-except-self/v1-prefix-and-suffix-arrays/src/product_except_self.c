#include "product_except_self.h"

#include <stdlib.h>

#include "alloc.h"

int *product_except_self(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *left = xmalloc(size), *right = xmalloc(size), *answer = xmalloc(size);
    left[0] = 1;
    for (int i = 1; i < n; i++) left[i] = left[i - 1] * nums[i - 1];
    right[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] * nums[i + 1];
    for (int i = 0; i < n; i++) answer[i] = left[i] * right[i];
    free(left);
    free(right);
    return answer;
}
