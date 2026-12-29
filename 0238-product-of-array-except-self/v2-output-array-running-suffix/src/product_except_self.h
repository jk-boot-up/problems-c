#ifndef PRODUCT_EXCEPT_SELF_H
#define PRODUCT_EXCEPT_SELF_H

/* Returns an array whose element i is the product of all the other values. The caller frees it. */
int *product_except_self(const int *nums, int n);

#endif
