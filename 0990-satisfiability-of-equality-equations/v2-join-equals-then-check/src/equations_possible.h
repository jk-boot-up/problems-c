#ifndef EQUATIONS_POSSIBLE_H
#define EQUATIONS_POSSIBLE_H

#include <stdbool.h>

/* The n equations look like "a==b" or "a!=b". Returns whether numbers for the letters exist that fulfil all of them. */
bool equations_possible(char *const *equations, int n);

#endif
