#include "vertices_to_reach_all.h"

#include "vec.h"

Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m) {
    Vec out = {0};
    for (int v = 0; v < n; v++) {
        int i = 0;
        while (i < m && edges[i][1] != v) i++;
        if (i == m) vec_push(&out, v);
    }
    return out;
}
