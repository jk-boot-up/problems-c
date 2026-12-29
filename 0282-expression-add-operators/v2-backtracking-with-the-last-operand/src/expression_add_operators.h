#ifndef EXPRESSION_ADD_OPERATORS_H
#define EXPRESSION_ADD_OPERATORS_H

#include "vec.h"

/*
 * Puts +, - or * between some of the at most 10 digits of num. Returns all expressions with the value target, in any order;
 * their numbers have no zeros in front.
 */
StrVec add_operators(const char *num, int target);

#endif
