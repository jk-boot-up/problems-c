#include "busiest_servers.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec busiest_servers(int k, const int *arrival, const int *load, int n) {
    int *free_at = xcalloc((size_t)k, sizeof *free_at), *handled = xcalloc((size_t)k, sizeof *handled), most = 0;
    for (int i = 0; i < n; i++) {
        for (int step = 0; step < k; step++) {
            int s = (i + step) % k;
            if (free_at[s] > arrival[i]) continue;
            free_at[s] = arrival[i] + load[i];
            most = imax(most, ++handled[s]);
            break;
        }
    }
    Vec out = {0};
    for (int s = 0; s < k; s++) {
        if (handled[s] == most) vec_push(&out, s);
    }
    free(free_at);
    free(handled);
    return out;
}
