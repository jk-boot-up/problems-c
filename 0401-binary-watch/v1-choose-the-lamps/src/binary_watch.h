#ifndef BINARY_WATCH_H
#define BINARY_WATCH_H

#include "vec.h"

/*
 * A watch shows the hour (0 to 11) with four lamps and the minute with six, in binary. Returns all times, like "3:05", for
 * which this many lamps are on, in any order. The caller frees them.
 */
StrVec read_binary_watch(int turned_on);

#endif
