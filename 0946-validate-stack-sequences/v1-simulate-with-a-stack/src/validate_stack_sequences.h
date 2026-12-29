#ifndef VALIDATE_STACK_SEQUENCES_H
#define VALIDATE_STACK_SEQUENCES_H

#include <stdbool.h>

/*
 * Both arrays hold the same n different numbers. Returns whether a stack that receives them in the order pushed can give
 * them back in the order popped. The array pushed may be overwritten.
 */
bool validate_stack_sequences(int *pushed, const int *popped, int n);

#endif
