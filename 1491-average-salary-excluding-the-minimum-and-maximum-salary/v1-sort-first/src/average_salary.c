#include "average_salary.h"

#include <stdlib.h>

#include "util.h"

double average(const int *salary, int n) {
    int *sorted = copy_ints(salary, n);
    sort_ints(sorted, n);
    double sum = 0;
    for (int i = 1; i < n - 1; i++) sum += sorted[i];
    free(sorted);
    return sum / (n - 2);
}
