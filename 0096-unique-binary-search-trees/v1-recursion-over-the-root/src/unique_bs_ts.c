#include "unique_bs_ts.h"

int num_trees(int n) {
    if (n <= 1) return 1;
    int count = 0;
    for (int root = 1; root <= n; root++) count += num_trees(root - 1) * num_trees(n - root);
    return count;
}
