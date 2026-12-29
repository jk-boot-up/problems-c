#include "can_place_flowers.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

bool can_place_flowers(const int *flowerbed, int size, int n) {
    int *bed = copy_ints(flowerbed, size);
    for (int i = 0; i < size && n > 0; i++) {
        bool left_empty = i == 0 || bed[i - 1] == 0;
        bool right_empty = i == size - 1 || bed[i + 1] == 0;
        if (bed[i] == 0 && left_empty && right_empty) {
            bed[i] = 1;
            n--;
        }
    }
    free(bed);
    return n <= 0;
}
