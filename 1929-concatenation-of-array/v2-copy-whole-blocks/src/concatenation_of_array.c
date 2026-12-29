#include "concatenation_of_array.h"

#include <stdlib.h>
#include <string.h>

void get_concatenation(const int *nums, int n, int *out) {
    size_t size = (size_t)n * sizeof *nums;
    memcpy(out, nums, size);
    memcpy(out + n, nums, size);
}
