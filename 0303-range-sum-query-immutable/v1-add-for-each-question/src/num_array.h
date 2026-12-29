#ifndef NUM_ARRAY_H
#define NUM_ARRAY_H

/* An array that never changes and answers questions for sums. Release it with num_array_free. */
typedef struct NumArray NumArray;

/* Works with a copy of nums. */
NumArray *num_array_create(const int *nums, int n);
/* Returns the sum of the numbers from index left to index right. */
int num_array_sum_range(const NumArray *a, int left, int right);
void num_array_free(NumArray *a);

#endif
