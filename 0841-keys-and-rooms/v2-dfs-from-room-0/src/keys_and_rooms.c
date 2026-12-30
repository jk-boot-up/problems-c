#include "keys_and_rooms.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

bool can_visit_all_rooms(const Vec *rooms, int n) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, visited = 1;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        const Vec *keys = &rooms[stack[--size]];
        for (int i = 0; i < keys->len; i++) {
            int key = keys->data[i];
            if (seen[key]) continue;
            seen[key] = true;
            visited++;
            stack[size++] = key;
        }
    }
    free(seen);
    free(stack);
    return visited == n;
}
