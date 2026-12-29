#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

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

#endif
