#ifndef ADJACENT_SAME_COLOR_H
#define ADJACENT_SAME_COLOR_H

/*
 * n elements have no color (0) at first. Each of the count queries {index, color} paints one of them. Writes to out[q] how
 * many neighbours have the same color after query q.
 */
void color_the_array(int n, int (*queries)[2], int count, int *out);

#endif
