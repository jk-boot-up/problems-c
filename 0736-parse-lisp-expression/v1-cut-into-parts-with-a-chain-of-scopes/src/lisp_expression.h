#ifndef LISP_EXPRESSION_H
#define LISP_EXPRESSION_H

/*
 * Returns the value of a valid expression: a number, a variable, "(add e1 e2)", "(mult e1 e2)" or "(let v1 e1 v2 e2 ... e)".
 */
int evaluate(const char *expression);

#endif
