#ifndef POLYGON_TRIANGULATION_H
#define POLYGON_TRIANGULATION_H

/*
 * A convex polygon with n >= 3 corners is cut into triangles; each one costs the product of the values at its corners.
 * Returns the lowest total cost.
 */
int min_score_triangulation(const int *values, int n);

#endif
