#ifndef DETECT_SQUARES_H
#define DETECT_SQUARES_H

/* Points with coordinates from 0 to 1000. Release it with detect_squares_free. */
typedef struct DetectSquares DetectSquares;

DetectSquares *detect_squares_create(void);
/* Adds the point; equal points count separately. */
void detect_squares_add(DetectSquares *d, const int point[2]);
/* Returns in how many ways three added points form a square, with sides parallel to the axes, together with this point. */
int detect_squares_count(const DetectSquares *d, const int point[2]);
void detect_squares_free(DetectSquares *d);

#endif
