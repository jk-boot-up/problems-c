#include "task_manager.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct {
    int priority, id, user;
} Task;

struct TaskManager {
    HashMap priority; /* of each task */
    Task *order;      /* sorted by priority and id */
    int size, capacity;
};

/* Returns the index of the first task that does not come in front of the one with this priority and id. */
static int place_of(const TaskManager *m, int priority, int id) {
    int lo = 0, hi = m->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        const Task *t = &m->order[mid];
        if (t->priority < priority || (t->priority == priority && t->id < id)) lo = mid + 1; else hi = mid;
    }
    return lo;
}

TaskManager *task_manager_create(int (*tasks)[3], int n) {
    TaskManager *m = xcalloc(1, sizeof *m);
    for (int i = 0; i < n; i++) task_manager_add(m, tasks[i][0], tasks[i][1], tasks[i][2]);
    return m;
}

void task_manager_add(TaskManager *m, int user_id, int task_id, int priority) {
    if (m->size == m->capacity) {
        m->capacity = 2 * m->capacity + 8;
        m->order = xrealloc(m->order, (size_t)m->capacity * sizeof(Task));
    }
    int at = place_of(m, priority, task_id);
    memmove(m->order + at + 1, m->order + at, (size_t)(m->size++ - at) * sizeof(Task));
    m->order[at] = (Task){priority, task_id, user_id};
    map_put(&m->priority, task_id, priority);
}

/* Removes the task and returns its user. */
static int take(TaskManager *m, int task_id) {
    int at = place_of(m, (int)map_get(&m->priority, task_id, 0), task_id), user = m->order[at].user;
    memmove(m->order + at, m->order + at + 1, (size_t)(--m->size - at) * sizeof(Task));
    map_remove(&m->priority, task_id);
    return user;
}

void task_manager_edit(TaskManager *m, int task_id, int new_priority) {
    task_manager_add(m, take(m, task_id), task_id, new_priority);
}

void task_manager_rmv(TaskManager *m, int task_id) { take(m, task_id); }

int task_manager_exec_top(TaskManager *m) { return m->size == 0 ? -1 : take(m, m->order[m->size - 1].id); }

void task_manager_free(TaskManager *m) {
    map_free(&m->priority);
    free(m->order);
    free(m);
}
