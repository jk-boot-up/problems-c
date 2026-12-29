#ifndef NUM_ARRAY_H
#define NUM_ARRAY_H

/* An array that answers questions for sums and can be changed. Release it with num_array_free. */
typedef struct NumArray NumArray;

/* Works with a copy of nums. */
NumArray *num_array_create(const int *nums, int n);
void num_array_update(NumArray *a, int index, int val);
/* Returns the sum of the numbers from index left to index right. */
int num_array_sum_range(const NumArray *a, int left, int right);
void num_array_free(NumArray *a);

#endif
