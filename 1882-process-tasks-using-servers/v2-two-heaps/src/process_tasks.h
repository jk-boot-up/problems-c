#ifndef PROCESS_TASKS_H
#define PROCESS_TASKS_H

/*
 * Task j arrives in second j and needs tasks[j] seconds. The next waiting task goes to the free server with the smallest
 * weight (then index); if none is free, it waits. Writes the index of the server for each of the m tasks to out.
 */
void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out);

#endif
