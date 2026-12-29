#ifndef JOB_SCHEDULING_H
#define JOB_SCHEDULING_H

/* Job i runs from start[i] to end[i] and earns profit[i]. Returns the largest profit of jobs that do not overlap. */
int job_scheduling(const int *start, const int *end, const int *profit, int n);

#endif
