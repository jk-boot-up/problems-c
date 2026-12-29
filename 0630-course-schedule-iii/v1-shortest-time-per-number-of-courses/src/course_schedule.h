#ifndef COURSE_SCHEDULE_H
#define COURSE_SCHEDULE_H

/*
 * Each of the n courses is {duration, last day}; they are taken one after another from day 1 on, and each has to end by its
 * last day. Returns how many can be taken at most.
 */
int schedule_course(int (*courses)[2], int n);

#endif
