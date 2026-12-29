#include "hamming_distance.h"

int hamming_distance(int x, int y) {
    int count = 0;
    for (int z = x ^ y; z != 0; z &= z - 1) count++; /* removes the lowest 1 */
    return count;
}
