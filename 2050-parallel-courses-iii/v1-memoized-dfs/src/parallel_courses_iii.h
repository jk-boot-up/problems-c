#ifndef PARALLEL_COURSES_III_H
#define PARALLEL_COURSES_III_H

/*
 * Course i (1 to n) takes time[i - 1] months; a relation {a, b} says that a must be finished before b starts. Returns the
 * months until all are finished if any number of courses can run at once.
 */
int minimum_time(int n, int (*relations)[2], int count, const int *time);

#endif
