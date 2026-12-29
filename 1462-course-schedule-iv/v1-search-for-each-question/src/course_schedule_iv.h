#ifndef COURSE_SCHEDULE_IV_H
#define COURSE_SCHEDULE_IV_H

#include <stdbool.h>

/*
 * Each pair {a, b} of the pre_count prerequisites means that course a must be taken before course b. Writes to out[i]
 * whether queries[i][0] must be taken, directly or indirectly, before queries[i][1].
 */
void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out);

#endif
