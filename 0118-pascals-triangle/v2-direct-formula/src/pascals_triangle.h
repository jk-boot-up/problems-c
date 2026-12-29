#ifndef PASCALS_TRIANGLE_H
#define PASCALS_TRIANGLE_H

#include "vec.h"

/* Returns the first num_rows rows of Pascal's triangle. The caller frees them. */
Vec2 generate(int num_rows);

#endif
