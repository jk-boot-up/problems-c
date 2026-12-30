#include "product_except_self.h"

#include <stdlib.h>

#include "alloc.h"

int *product_except_self(const int *nums, int n) {
    int *answer = xmalloc((size_t)n * sizeof *answer);
    answer[0] = 1;
    for (int i = 1; i < n; i++) {
        answer[i] = answer[i - 1] * nums[i - 1];
    }
    int suffix = 1;
    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= nums[i];
    }
    return answer;
}
