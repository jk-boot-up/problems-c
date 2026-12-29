#ifndef REMOVE_BOXES_H
#define REMOVE_BOXES_H

/* Each step removes k neighbouring boxes of one color and gives k * k points. Returns the most points for all n boxes. */
int remove_boxes(const int *boxes, int n);

#endif
