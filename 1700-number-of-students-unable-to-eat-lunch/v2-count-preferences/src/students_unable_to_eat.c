#include "students_unable_to_eat.h"

int count_students(const int *students, const int *sandwiches, int n) {
    int want[2] = {0};
    for (int i = 0; i < n; i++) want[students[i]]++;
    for (int i = 0; i < n; i++) {
        if (want[sandwiches[i]] == 0) return n - i;
        want[sandwiches[i]]--;
    }
    return 0;
}
