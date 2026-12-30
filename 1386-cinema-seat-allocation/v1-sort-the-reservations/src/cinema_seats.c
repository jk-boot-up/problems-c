#include "cinema_seats.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_number_of_families(int n, int (*reserved)[2], int count) {
    int (*seats)[2] = xmalloc((size_t)count * sizeof *seats), families = 2 * n;
    memcpy(seats, reserved, (size_t)count * sizeof *seats);
    qsort(seats, (size_t)count, sizeof *seats, cmp_first);
    for (int i = 0; i < count;) {
        bool left = true, middle = true, right = true;
        for (int row = seats[i][0]; i < count && seats[i][0] == row; i++) {
            int seat = seats[i][1];
            if (seat >= 2 && seat <= 5) left = false;
            if (seat >= 4 && seat <= 7) middle = false;
            if (seat >= 6 && seat <= 9) right = false;
        }
        if (left && right) continue;
        families -= left || right || middle ? 1 : 2;
    }
    free(seats);
    return families;
}
