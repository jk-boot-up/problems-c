#include "unique_bs_ts.h"

int num_trees(int n) {
    long long catalan = 1;
    for (int k = 0; k < n; k++) catalan = catalan * 2 * (2 * k + 1) / (k + 2);
    return (int)catalan;
}
