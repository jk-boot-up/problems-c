#ifndef AVERAGE_PASS_RATIO_H
#define AVERAGE_PASS_RATIO_H

/*
 * Each of the n classes is {students who will pass, all students}; the extra students, who all pass, are distributed.
 * Returns the largest possible average of the pass ratios.
 */
double max_average_ratio(int (*classes)[2], int n, int extra_students);

#endif
