#include "jewels_and_stones.h"

#include <stdbool.h>

int num_jewels_in_stones(const char *jewels, const char *stones) {
    bool is_jewel[128] = {0};
    for (; *jewels; jewels++) is_jewel[(int)*jewels] = true;
    int count = 0;
    for (; *stones; stones++) count += is_jewel[(int)*stones];
    return count;
}
