#include "average_salary.h"

#include <limits.h>

#include "util.h"

double average(const int *salary, int n) {
    long long sum = 0;
    int min = INT_MAX, max = INT_MIN;
    for (int i = 0; i < n; i++) {
        sum += salary[i];
        min = imin(min, salary[i]);
        max = imax(max, salary[i]);
    }
    return (double)(sum - min - max) / (n - 2);
}
