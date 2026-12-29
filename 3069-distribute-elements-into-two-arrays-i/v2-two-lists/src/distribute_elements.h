#ifndef DISTRIBUTE_ELEMENTS_H
#define DISTRIBUTE_ELEMENTS_H

/*
 * The first number goes to one list, the second to another, and each further one to the first list if its last number is
 * larger, otherwise to the second. Writes the first list followed by the second to out, which has room for n >= 2 numbers.
 */
void result_array(const int *nums, int n, int *out);

#endif
