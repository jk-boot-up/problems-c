#ifndef CRITICAL_POINTS_H
#define CRITICAL_POINTS_H

#include "list_node.h"

/*
 * An inner node of the list (with at least 2 nodes) is critical if it is larger or smaller than both neighbours. Writes the
 * smallest and the largest distance between two critical nodes to out, or -1 and -1 if there are fewer than two.
 */
void nodes_between_critical_points(const ListNode *head, int out[2]);

#endif
