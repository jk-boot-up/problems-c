#ifndef COURSE_SCHEDULE_H
#define COURSE_SCHEDULE_H

#include <stdbool.h>

/* prerequisites[i] = {a, b}: course b must be taken before a. Returns whether all courses can be taken. */
bool can_finish(int num_courses, int (*prerequisites)[2], int n);

#endif
