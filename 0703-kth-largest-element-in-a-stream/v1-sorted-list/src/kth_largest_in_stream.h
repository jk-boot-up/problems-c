#ifndef KTH_LARGEST_IN_STREAM_H
#define KTH_LARGEST_IN_STREAM_H

/* Knows the k-th largest of all numbers so far. Release it with kth_largest_free. */
typedef struct KthLargest KthLargest;

/* n may be k - 1, but not smaller. */
KthLargest *kth_largest_create(int k, const int *nums, int n);
/* Adds a number and returns the k-th largest one. */
int kth_largest_add(KthLargest *s, int val);
void kth_largest_free(KthLargest *s);

#endif
