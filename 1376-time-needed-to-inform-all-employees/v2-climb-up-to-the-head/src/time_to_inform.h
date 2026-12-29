#ifndef TIME_TO_INFORM_H
#define TIME_TO_INFORM_H

/*
 * manager[i] is the manager of employee i, or -1 for the head. Employee i needs inform_time[i] minutes to inform all direct
 * subordinates. Returns the minutes until all n employees know a message of the head.
 */
int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time);

#endif
