#ifndef SINGLE_THREADED_CPU_H
#define SINGLE_THREADED_CPU_H

/*
 * Task i arrives at time tasks[i][0] and takes tasks[i][1]. A free processor starts the shortest waiting task, the one with
 * the smallest index if several. Writes the n indices in the order of processing to order.
 */
void get_order(int (*tasks)[2], int n, int *order);

#endif
