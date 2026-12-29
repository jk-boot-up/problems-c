#ifndef HAPPY_STRING_H
#define HAPPY_STRING_H

/*
 * A happy string consists of a, b and c, with no equal neighbours. Returns the k-th one of length n in alphabetical order,
 * or "" if there are fewer. The caller frees the result.
 */
char *get_happy_string(int n, int k);

#endif
