#ifndef PREDICT_THE_WINNER_H
#define PREDICT_THE_WINNER_H

#include <stdbool.h>

/*
 * Two players take turns and remove a number from one of the two ends. Returns whether the first one can get at least as much
 * as the second one.
 */
bool predict_the_winner(const int *nums, int n);

#endif
