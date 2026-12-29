#ifndef FIRST_BAD_VERSION_H
#define FIRST_BAD_VERSION_H

#include <stdbool.h>

/* Returns whether a version is bad. All versions after a bad one are bad, too. */
typedef bool (*IsBadVersion)(int version);

/* Returns the first bad one of the versions 1 to n; there is at least one. */
int first_bad_version(int n, IsBadVersion is_bad_version);

#endif
