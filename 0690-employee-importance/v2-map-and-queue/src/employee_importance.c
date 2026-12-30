#include "employee_importance.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

int get_importance(const Employee *employees, int n, int id) {
    HashMap by_id = {0}; /* id -> index in the list */
    for (int i = 0; i < n; i++) map_put(&by_id, employees[i].id, i);
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, total = 0;
    queue[tail++] = id;
    for (int head = 0; head < tail; head++) {
        const Employee *e = &employees[map_get(&by_id, queue[head], 0)];
        total += e->importance;
        for (int i = 0; i < e->count; i++) queue[tail++] = e->subordinates[i];
    }
    map_free(&by_id);
    free(queue);
    return total;
}
