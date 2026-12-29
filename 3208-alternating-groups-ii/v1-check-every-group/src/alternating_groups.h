#ifndef ALTERNATING_GROUPS_H
#define ALTERNATING_GROUPS_H

/* The n tiles form a circle. Returns how many groups of k neighbouring tiles have alternating colors. 3 <= k <= n. */
int number_of_alternating_groups(const int *colors, int n, int k);

#endif
