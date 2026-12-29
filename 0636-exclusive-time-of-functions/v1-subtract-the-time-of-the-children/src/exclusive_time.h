#ifndef EXCLUSIVE_TIME_H
#define EXCLUSIVE_TIME_H

/*
 * Each of the count logs is "id:start:time" or "id:end:time" (the end of this unit of time). Writes to time[i], for the n
 * functions, how long function i ran without the functions it called.
 */
void exclusive_time(int n, char *const *logs, int count, int *time);

#endif
