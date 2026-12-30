#include "task_manager.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"

struct TaskManager {
    HashMap user, priority; /* of each task */
    Heap heap;              /* -priority and -id, so that the largest are on top; can be outdated */
};

TaskManager *task_manager_create(int (*tasks)[3], int n) {
    TaskManager *m = xcalloc(1, sizeof *m);
    for (int i = 0; i < n; i++) task_manager_add(m, tasks[i][0], tasks[i][1], tasks[i][2]);
    return m;
}

void task_manager_add(TaskManager *m, int user_id, int task_id, int priority) {
    map_put(&m->user, task_id, user_id);
    task_manager_edit(m, task_id, priority);
}

void task_manager_edit(TaskManager *m, int task_id, int new_priority) {
    map_put(&m->priority, task_id, new_priority);
    heap_push(&m->heap, -(long long)new_priority, -(long long)task_id, 0);
}

void task_manager_rmv(TaskManager *m, int task_id) { map_remove(&m->priority, task_id); }

int task_manager_exec_top(TaskManager *m) {
    while (m->heap.len > 0) {
        HeapItem top = heap_pop(&m->heap);
        long long task = -top.key2;
        if (map_get(&m->priority, task, -1) != -top.key) continue;
        map_remove(&m->priority, task);
        return (int)map_get(&m->user, task, -1);
    }
    return -1;
}

void task_manager_free(TaskManager *m) {
    map_free(&m->user);
    map_free(&m->priority);
    heap_free(&m->heap);
    free(m);
}
