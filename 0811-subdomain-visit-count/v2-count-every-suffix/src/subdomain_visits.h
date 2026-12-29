#ifndef SUBDOMAIN_VISITS_H
#define SUBDOMAIN_VISITS_H

#include "vec.h"

/*
 * Each of the n entries is a count and a domain, like "9001 discuss.leetcode.com"; a visit also counts for all parents of
 * the domain. Returns an entry for each domain and parent, in any order. The caller frees the result.
 */
StrVec subdomain_visits(char *const *cpdomains, int n);

#endif
