#include "number_of_provinces.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static void visit(int n, int is_connected[n][n], int city, bool *seen) {
    seen[city] = true;
    for (int next = 0; next < n; next++) {
        if (is_connected[city][next] == 1 && !seen[next]) visit(n, is_connected, next, seen);
    }
}

int find_circle_num(int n, int is_connected[n][n]) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int provinces = 0;
    for (int city = 0; city < n; city++) {
        if (seen[city]) continue;
        provinces++;
        visit(n, is_connected, city, seen);
    }
    free(seen);
    return provinces;
}
