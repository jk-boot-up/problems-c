#ifndef ACCOUNTS_MERGE_H
#define ACCOUNTS_MERGE_H

#include "vec.h"

/*
 * Each account is a name followed by emails. Accounts with a common email belong to one person. Writes one account per
 * person to merged, which has room for n: the name and all emails, sorted. Returns their number; the caller frees them.
 */
int accounts_merge(const StrVec *accounts, int n, StrVec *merged);

#endif
