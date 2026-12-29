#include "students_unable_to_eat.h"

#include <stdlib.h>

#include "util.h"

int count_students(const int *students, const int *sandwiches, int n) {
    int *queue = copy_ints(students, n), head = 0, waiting = n, top = 0, refused = 0; /* a ring */
    while (refused < waiting) {
        int student = queue[head];
        head = (head + 1) % n;
        waiting--;
        if (student == sandwiches[top]) {
            top++;
            refused = 0;
        } else {
            queue[(head + waiting++) % n] = student;
            refused++;
        }
    }
    free(queue);
    return waiting;
}
