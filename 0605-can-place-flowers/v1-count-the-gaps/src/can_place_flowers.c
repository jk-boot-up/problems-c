#include "can_place_flowers.h"

#include <stdbool.h>

bool can_place_flowers(const int *flowerbed, int size, int n) {
    int empty = 1, room = 0; /* as if there were an empty place before the bed */
    for (int i = 0; i < size; i++) {
        if (flowerbed[i] == 0) {
            empty++;
        } else {
            room += (empty - 1) / 2;
            empty = 0;
        }
    }
    room += empty / 2;
    return room >= n;
}
