#ifndef LONGEST_COMMON_PREFIX_H
#define LONGEST_COMMON_PREFIX_H

/* Returns the longest string that all n strings start with. The caller frees it. */
char *longest_common_prefix(char *const *strs, int n);

#endif
