#ifndef PARTITION_LABELS_H
#define PARTITION_LABELS_H

#include "vec.h"

/* Cuts s into as many parts as possible so that every letter is in one part only. Returns their lengths; the caller frees them. */
Vec partition_labels(const char *s);

#endif
