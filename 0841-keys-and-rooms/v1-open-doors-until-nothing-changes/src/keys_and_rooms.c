#include "keys_and_rooms.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

bool can_visit_all_rooms(const Vec *rooms, int n) {
    bool *open = xcalloc((size_t)n, sizeof *open);
    open[0] = true;
    int count = 1, before = 0;
    while (count > before) {
        before = count;
        for (int room = 0; room < n; room++) {
            if (!open[room]) continue;
            for (int i = 0; i < rooms[room].len; i++) {
                int key = rooms[room].data[i];
                if (!open[key]) count++;
                open[key] = true;
            }
        }
    }
    free(open);
    return count == n;
}
