#ifndef COURSE_SCHEDULE_II_H
#define COURSE_SCHEDULE_II_H

#include "vec.h"

/*
 * prerequisites[i] = {a, b}: course b must be taken before a. Returns an order in which all courses can be taken, or an
 * empty one if there is none. The caller frees it.
 */
Vec find_order(int num_courses, int (*prerequisites)[2], int n);

#endif
