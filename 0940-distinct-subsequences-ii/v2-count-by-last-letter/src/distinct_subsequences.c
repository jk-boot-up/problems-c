#include "distinct_subsequences.h"

int distinct_subseq_ii(const char *s) {
    const int mod = 1000000007;
    long long ends[26] = {0}, total = 0; /* ends: number of subsequences by their last letter */
    for (; *s; s++) {
        long long now = (total + 1) % mod;
        total = (total + now - ends[*s - 'a'] + mod) % mod;
        ends[*s - 'a'] = now;
    }
    return (int)total;
}
