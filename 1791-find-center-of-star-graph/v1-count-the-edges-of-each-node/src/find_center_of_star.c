#include "find_center_of_star.h"

#include <stdlib.h>

#include "alloc.h"

int find_center(int (*edges)[2], int count) {
    int *degree = xcalloc((size_t)count + 2, sizeof *degree), center = 1;
    for (int i = 0; i < count; i++) {
        degree[edges[i][0]]++;
        degree[edges[i][1]]++;
    }
    while (degree[center] < count) center++;
    free(degree);
    return center;
}
