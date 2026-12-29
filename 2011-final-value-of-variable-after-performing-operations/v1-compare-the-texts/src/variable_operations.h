#ifndef VARIABLE_OPERATIONS_H
#define VARIABLE_OPERATIONS_H

/* X starts at 0; each operation is "++X", "X++", "--X" or "X--". Returns the final value of X. */
int final_value_after_operations(char *const *operations, int n);

#endif
