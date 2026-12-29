#ifndef MINIMUM_TIME_DIFFERENCE_H
#define MINIMUM_TIME_DIFFERENCE_H

/* Returns the smallest difference in minutes between two of the n >= 2 times "HH:MM"; the clock starts again at 24:00. */
int find_min_difference(char *const *time_points, int n);

#endif
