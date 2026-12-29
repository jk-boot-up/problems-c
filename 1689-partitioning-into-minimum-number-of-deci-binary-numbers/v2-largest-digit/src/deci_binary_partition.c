#include "deci_binary_partition.h"

#include "util.h"

int min_partitions(const char *n) {
    int largest = 0;
    for (; *n; n++) largest = imax(largest, *n - '0');
    return largest;
}
