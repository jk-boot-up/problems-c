#ifndef COMPARE_VERSION_NUMBERS_H
#define COMPARE_VERSION_NUMBERS_H

/* Compares versions such as "1.10.3" and returns -1, 0 or 1. Missing revisions count as 0. */
int compare_version(const char *version1, const char *version2);

#endif
