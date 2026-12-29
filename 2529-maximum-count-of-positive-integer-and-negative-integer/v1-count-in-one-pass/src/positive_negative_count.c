#include "positive_negative_count.h"

#include "util.h"

int maximum_count(const int *nums, int n) {
    int positive = 0, negative = 0;
    for (int i = 0; i < n; i++) {
        positive += nums[i] > 0;
        negative += nums[i] < 0;
    }
    return imax(positive, negative);
}
