#ifndef IMAGE_OVERLAP_H
#define IMAGE_OVERLAP_H

/*
 * Both images are n x n cells of 0 and 1. The first one is moved in any direction, without turning it. Returns the largest
 * number of ones that lie on ones.
 */
int largest_overlap(int n, int img1[n][n], int img2[n][n]);

#endif
