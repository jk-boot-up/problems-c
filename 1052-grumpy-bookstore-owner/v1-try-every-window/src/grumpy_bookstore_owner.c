#include "grumpy_bookstore_owner.h"

#include "util.h"

int max_satisfied(const int *customers, const int *grumpy, int n, int minutes) {
    int best = 0;
    for (int from = 0; from + minutes <= n; from++) {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            if (grumpy[i] == 0 || (i >= from && i < from + minutes)) sum += customers[i];
        }
        best = imax(best, sum);
    }
    return best;
}
