#ifndef MAKE_COMPLEMENTARY_H
#define MAKE_COMPLEMENTARY_H

/*
 * One move replaces a number by any from 1 to limit. Returns the fewest moves after which nums[i] + nums[n - 1 - i] is the
 * same for all i; n is even.
 */
int min_moves(const int *nums, int n, int limit);

#endif
