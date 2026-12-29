#ifndef REMOVE_OCCURRENCES_H
#define REMOVE_OCCURRENCES_H

/* Removes the first occurrence of part from s until there is none left. The caller frees the result. */
char *remove_occurrences(const char *s, const char *part);

#endif
