//// h
/* Tasks with a user and a priority. Release it with task_manager_free. */
typedef struct TaskManager TaskManager;

/* Each of the n tasks is {user, task, priority}. */
TaskManager *task_manager_create(int (*tasks)[3], int n);
void task_manager_add(TaskManager *m, int user_id, int task_id, int priority);
void task_manager_edit(TaskManager *m, int task_id, int new_priority);
void task_manager_rmv(TaskManager *m, int task_id);
/* Removes the task with the highest priority (of several the largest id) and returns its user, or -1 if there is none. */
int task_manager_exec_top(TaskManager *m);
void task_manager_free(TaskManager *m);
//// v1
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
//// v2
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
//// sub
Sorted set => Sorted array
A.arr('sorted set (priority => A.arr('sorted array (priority
Keep exactly one entry per task in a TreeSet and remove it when something changes. => Keep exactly one entry per task in a sorted array and remove it when something changes.
**No outdated entries.** The set is ordered by priority and task id. Thanks to the map, the old entry of a task is known and can be deleted directly. => **No outdated entries.** The array is ordered by priority and task id. Thanks to the map, the old entry of a task is known; a binary search finds it.
**O(log n)** — per call. => **O(n)** — per change in the worst case: the search takes O(log n), but `memmove` shifts the entries behind it. The top is the last entry, so `execTop` takes O(1).
//// test
TEST(examples) {
    TaskManager *m = task_manager_create(ROWS(3, {1, 101, 10}, {2, 102, 20}, {3, 103, 15}));
    task_manager_add(m, 4, 104, 5);
    task_manager_edit(m, 102, 8);
    CHECK_INT(3, task_manager_exec_top(m));
    task_manager_rmv(m, 101);
    task_manager_add(m, 5, 105, 15);
    CHECK_INT(5, task_manager_exec_top(m));
    task_manager_edit(m, 104, 8);
    CHECK_INT(4, task_manager_exec_top(m));
    CHECK_INT(2, task_manager_exec_top(m));
    CHECK_INT(-1, task_manager_exec_top(m));
    task_manager_free(m);
}

TEST(matches_scan) {
    enum { TASKS = 40 };
    TaskManager *m = task_manager_create(NULL, 0);
    int user[TASKS] = {0}, priority[TASKS];
    for (int i = 0; i < TASKS; i++) priority[i] = -1; /* not there */
    unsigned seed = 11;
    for (int step = 0; step < 3000; step++) {
        seed = seed * 1103515245u + 12345u;
        int id = (int)(seed / 65536 % TASKS), value = (int)(seed / 4194304 % 15);
        if (step % 4 == 3) {
            int best = -1;
            for (int i = 0; i < TASKS; i++) {
                if (priority[i] >= 0 && (best < 0 || priority[i] >= priority[best])) best = i;
            }
            CHECK_INT(best < 0 ? -1 : user[best], task_manager_exec_top(m));
            if (best >= 0) priority[best] = -1;
        } else if (priority[id] < 0) {
            user[id] = step;
            task_manager_add(m, step, id, value);
            priority[id] = value;
        } else if (value < 5) {
            task_manager_rmv(m, id);
            priority[id] = -1;
        } else {
            task_manager_edit(m, id, value);
            priority[id] = value;
        }
    }
    task_manager_free(m);
}
