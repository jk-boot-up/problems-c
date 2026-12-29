#ifndef REMOVE_OUTER_PARENTHESES_H
#define REMOVE_OUTER_PARENTHESES_H

/*
 * s is a valid row of parentheses. Splits it into as many valid parts as possible and drops the outer pair of each part. The
 * caller frees the result.
 */
char *remove_outer_parentheses(const char *s);

#endif
