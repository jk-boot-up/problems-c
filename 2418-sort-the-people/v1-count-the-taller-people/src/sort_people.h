#ifndef SORT_PEOPLE_H
#define SORT_PEOPLE_H

/*
 * Writes the names to out, from the tallest person to the smallest; the n heights are different. The strings still belong
 * to names.
 */
void sort_people(char *const *names, const int *heights, int n, const char **out);

#endif
