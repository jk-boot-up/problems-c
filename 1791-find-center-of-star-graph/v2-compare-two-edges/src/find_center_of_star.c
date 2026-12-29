#include "find_center_of_star.h"

int find_center(int (*edges)[2], int count) {
    (void)count; /* two edges are enough */
    int a = edges[0][0], b = edges[0][1];
    return a == edges[1][0] || a == edges[1][1] ? a : b;
}
