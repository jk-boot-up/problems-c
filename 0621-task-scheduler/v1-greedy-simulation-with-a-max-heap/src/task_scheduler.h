#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

/* Each letter A to Z is a task of one unit; equal tasks need n units between them. Returns the shortest total time. */
int least_interval(const char *tasks, int n);

#endif
