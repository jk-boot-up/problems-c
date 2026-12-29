#include "find_in_mountain_array.h"

int find_in_mountain_array(int target, Get get, int length) {
    for (int i = 0; i < length; i++) {
        if (get(i) == target) return i;
    }
    return -1;
}
