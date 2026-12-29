#include "hamming_distance.h"

int hamming_distance(int x, int y) {
    int distance = 0;
    for (; x > 0 || y > 0; x /= 2, y /= 2) distance += x % 2 != y % 2;
    return distance;
}
