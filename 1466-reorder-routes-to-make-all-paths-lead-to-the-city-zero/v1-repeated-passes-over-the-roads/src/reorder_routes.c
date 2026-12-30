#include "reorder_routes.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int min_reorder(int n, int (*connections)[2], int count) {
    bool *reached = xcalloc((size_t)n, sizeof *reached);
    reached[0] = true;
    int cities = 1, turned = 0;
    while (cities < n) {
        for (int i = 0; i < count; i++) {
            bool *from = &reached[connections[i][0]], *to = &reached[connections[i][1]];
            if (*from == *to) continue;
            if (*from) turned++; /* the road leads away from city 0 */
            *from = *to = true;
            cities++;
        }
    }
    free(reached);
    return turned;
}
