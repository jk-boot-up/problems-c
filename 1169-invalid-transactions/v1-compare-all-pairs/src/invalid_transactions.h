#ifndef INVALID_TRANSACTIONS_H
#define INVALID_TRANSACTIONS_H

#include "vec.h"

/*
 * Each transaction is "name,minute,amount,city"; names and cities have at most 10 letters. One is invalid if the amount is
 * over 1000, or if one with the same name in another city is at most 60 minutes away. Returns the invalid ones, in any order.
 */
StrVec invalid_transactions(char *const *transactions, int n);

#endif
