#include "grumpy_bookstore_owner.h"

#include "util.h"

int max_satisfied(const int *customers, const int *grumpy, int n, int minutes) {
    int calm = 0, saved = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (grumpy[i] == 0) calm += customers[i];
        else saved += customers[i];
        if (i >= minutes && grumpy[i - minutes] == 1) saved -= customers[i - minutes];
        best = imax(best, saved);
    }
    return calm + best;
}
