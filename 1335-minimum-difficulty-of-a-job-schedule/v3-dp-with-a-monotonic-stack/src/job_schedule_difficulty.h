#ifndef JOB_SCHEDULE_DIFFICULTY_H
#define JOB_SCHEDULE_DIFFICULTY_H

/*
 * The n jobs are done in order on d days, at least one per day. A day is as hard as its hardest job. Returns the smallest
 * possible sum over all days, or -1.
 */
int min_difficulty(const int *jobs, int n, int d);

#endif
