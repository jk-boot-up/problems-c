#ifndef TASK_SCHEDULER_IN_ORDER_H
#define TASK_SCHEDULER_IN_ORDER_H

/*
 * Does one task a day in the given order. Between two tasks of the same type there must be at least space days. Returns the
 * day on which the last task is done.
 */
long long task_scheduler_ii(const int *tasks, int n, int space);

#endif
