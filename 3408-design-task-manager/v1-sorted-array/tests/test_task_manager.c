#include "task_manager.h"
#include "test.h"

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

int main(void) {
    RUN(examples);
    RUN(matches_scan);
    return test_failures != 0;
}
