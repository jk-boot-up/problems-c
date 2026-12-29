#include "third_maximum.h"

#include <stdlib.h>

int third_max(const int *nums, int n) {
    const int *first = NULL, *second = NULL, *third = NULL; /* NULL: not found yet */
    for (const int *x = nums; x < nums + n; x++) {
        if ((first && *x == *first) || (second && *x == *second)) continue;
        if (!first || *x > *first) {
            third = second;
            second = first;
            first = x;
        } else if (!second || *x > *second) {
            third = second;
            second = x;
        } else if (!third || *x > *third) {
            third = x;
        }
    }
    return third ? *third : *first;
}
