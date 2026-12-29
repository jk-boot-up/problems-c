#ifndef MAX_RUNNING_TIME_H
#define MAX_RUNNING_TIME_H

/*
 * n computers run at the same time; the count batteries can be exchanged at any moment. Returns the most minutes for which
 * all computers can run.
 */
long long max_run_time(int n, const int *batteries, int count);

#endif
