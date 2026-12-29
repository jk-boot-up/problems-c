#include "maximum_xor.h"

#include "util.h"

int find_maximum_xor(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) best = imax(best, nums[i] ^ nums[j]);
    }
    return best;
}
